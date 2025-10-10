#include "PluginProcessor.h"
#include "PluginEditor.h"

BetterPhaseAudioProcessor::BetterPhaseAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withInput("Sidechain", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, juce::Identifier("BetterPhase"), createParameterLayout()),
      fft(fftOrder)
{
    autoCompensate = parameters.getRawParameterValue("autoCompensate");

    // Initialize FFT buffers
    std::fill(mainFftData.begin(), mainFftData.end(), 0.0f);
    std::fill(sidechainFftData.begin(), sidechainFftData.end(), 0.0f);
}

BetterPhaseAudioProcessor::~BetterPhaseAudioProcessor()
{
}

juce::AudioProcessorValueTreeState::ParameterLayout BetterPhaseAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterBool>(
        "autoCompensate",
        "Auto Compensate",
        false));

    return layout;
}

const juce::String BetterPhaseAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool BetterPhaseAudioProcessor::acceptsMidi() const
{
    return false;
}

bool BetterPhaseAudioProcessor::producesMidi() const
{
    return false;
}

bool BetterPhaseAudioProcessor::isMidiEffect() const
{
    return false;
}

double BetterPhaseAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int BetterPhaseAudioProcessor::getNumPrograms()
{
    return 1;
}

int BetterPhaseAudioProcessor::getCurrentProgram()
{
    return 0;
}

void BetterPhaseAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String BetterPhaseAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void BetterPhaseAudioProcessor::changeProgramName(int index, const juce::String &newName)
{
    juce::ignoreUnused(index, newName);
}

void BetterPhaseAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(sampleRate, samplesPerBlock);
    fftDataIndex = 0;
    std::fill(mainFftData.begin(), mainFftData.end(), 0.0f);
    std::fill(sidechainFftData.begin(), sidechainFftData.end(), 0.0f);
}

void BetterPhaseAudioProcessor::releaseResources()
{
}

bool BetterPhaseAudioProcessor::isBusesLayoutSupported(const BusesLayout &layouts) const
{
    if (layouts.getMainInputChannelSet() != layouts.getMainOutputChannelSet())
        return false;

    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo() &&
        layouts.getMainInputChannelSet() != juce::AudioChannelSet::mono())
        return false;

    return true;
}

float BetterPhaseAudioProcessor::calculatePhaseFromFFT(const float *fftData)
{
    // Find the dominant frequency bin (excluding DC)
    int maxBin = 1;
    float maxMagnitude = 0.0f;

    for (int i = 1; i < fftSize / 2; ++i)
    {
        float real = fftData[i * 2];
        float imag = fftData[i * 2 + 1];
        float magnitude = std::sqrt(real * real + imag * imag);

        if (magnitude > maxMagnitude)
        {
            maxMagnitude = magnitude;
            maxBin = i;
        }
    }

    // Calculate phase at dominant frequency
    float real = fftData[maxBin * 2];
    float imag = fftData[maxBin * 2 + 1];

    float phaseRadians = std::atan2(imag, real);
    float phaseDegrees = phaseRadians * 180.0f / juce::MathConstants<float>::pi;

    return phaseDegrees;
}

void BetterPhaseAudioProcessor::analyzePhase()
{
    // Perform FFT on both signals
    fft.performFrequencyOnlyForwardTransform(mainFftData.data());
    fft.performFrequencyOnlyForwardTransform(sidechainFftData.data());

    // Calculate phases
    float sidechainPhase = calculatePhaseFromFFT(sidechainFftData.data());
    float mainPhase = calculatePhaseFromFFT(mainFftData.data());

    // Calculate relative phase (main relative to sidechain)
    float phaseDiff = mainPhase - sidechainPhase;

    // Normalize to -180 to +180 range
    while (phaseDiff > 180.0f)
        phaseDiff -= 360.0f;
    while (phaseDiff < -180.0f)
        phaseDiff += 360.0f;

    // Store values
    sidechainSignalPhase.store(0.0f); // Reference is always 0
    mainSignalPhase.store(phaseDiff);
    phaseDifferenceDegrees.store(phaseDiff);
}

void BetterPhaseAudioProcessor::processBlock(juce::AudioBuffer<float> &buffer, juce::MidiBuffer &midiMessages)
{
    juce::ignoreUnused(midiMessages);
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    auto numSamples = buffer.getNumSamples();

    // Clear extra output channels
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, numSamples);

    // Get main and sidechain inputs
    auto mainInputOutput = getBusBuffer(buffer, true, 0);
    auto sidechainInput = getBusBuffer(buffer, true, 1);

    // Check if we have sidechain input
    bool hasSidechain = sidechainInput.getNumChannels() > 0 && sidechainInput.getNumSamples() > 0;

    if (hasSidechain)
    {
        // Fill FFT buffers with incoming audio (left channel)
        auto *mainData = mainInputOutput.getReadPointer(0);
        auto *sidechainData = sidechainInput.getReadPointer(0);

        for (int sample = 0; sample < numSamples; ++sample)
        {
            mainFftData[fftDataIndex] = mainData[sample];
            sidechainFftData[fftDataIndex] = sidechainData[sample];

            fftDataIndex++;

            // When we have enough samples, perform FFT analysis
            if (fftDataIndex >= fftSize)
            {
                fftDataIndex = 0;

                // Apply windowing (Hann window)
                for (int i = 0; i < fftSize; ++i)
                {
                    float window = 0.5f * (1.0f - std::cos(2.0f * juce::MathConstants<float>::pi * i / (fftSize - 1)));
                    mainFftData[i] *= window;
                    sidechainFftData[i] *= window;
                }

                // Zero out imaginary parts
                for (int i = fftSize; i < fftSize * 2; ++i)
                {
                    mainFftData[i] = 0.0f;
                    sidechainFftData[i] = 0.0f;
                }

                analyzePhase();
            }
        }
    }

    // Pass through audio (no compensation yet)
    // Future: Add phase compensation based on autoCompensate parameter
}

bool BetterPhaseAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor *BetterPhaseAudioProcessor::createEditor()
{
    return new BetterPhaseAudioProcessorEditor(*this, parameters);
}

void BetterPhaseAudioProcessor::getStateInformation(juce::MemoryBlock &destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void BetterPhaseAudioProcessor::setStateInformation(const void *data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter()
{
    return new BetterPhaseAudioProcessor();
}