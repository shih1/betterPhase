#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class BetterPhaseAudioProcessor : public juce::AudioProcessor
{
public:
    BetterPhaseAudioProcessor();
    ~BetterPhaseAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout &layouts) const override;
    void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;

    juce::AudioProcessorEditor *createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String &newName) override;

    void getStateInformation(juce::MemoryBlock &destData) override;
    void setStateInformation(const void *data, int sizeInBytes) override;

    // Custom methods
    float getPhaseDifferenceDegrees() const { return phaseDifferenceDegrees.load(); }
    float getMainSignalPhase() const { return mainSignalPhase.load(); }
    float getSidechainSignalPhase() const { return sidechainSignalPhase.load(); }

private:
    // Audio Parameters Value Tree State
    juce::AudioProcessorValueTreeState parameters;

    std::atomic<float> *autoCompensate = nullptr;

    // Phase analysis variables
    std::atomic<float> phaseDifferenceDegrees{0.0f};
    std::atomic<float> mainSignalPhase{0.0f};
    std::atomic<float> sidechainSignalPhase{0.0f};

    // FFT for phase analysis
    static constexpr int fftOrder = 11;
    static constexpr int fftSize = 1 << fftOrder; // 2048

    juce::dsp::FFT fft;
    std::array<float, fftSize * 2> mainFftData;
    std::array<float, fftSize * 2> sidechainFftData;

    int fftDataIndex = 0;

    // Analysis
    void analyzePhase();
    float calculatePhaseFromFFT(const float *fftData);

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BetterPhaseAudioProcessor)
};