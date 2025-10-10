#include "PluginProcessor.h"
#include "PluginEditor.h"

BetterPhaseAudioProcessorEditor::BetterPhaseAudioProcessorEditor(BetterPhaseAudioProcessor &p, juce::AudioProcessorValueTreeState &vts)
    : AudioProcessorEditor(&p), audioProcessor(p), valueTreeState(vts)
{
  // Phase Display
  addAndMakeVisible(phaseDisplay);

  // Labels
  addAndMakeVisible(sidechainLabel);
  sidechainLabel.setText("Sidechain (Reference): 0.0°", juce::dontSendNotification);
  sidechainLabel.setJustificationType(juce::Justification::centred);
  sidechainLabel.setColour(juce::Label::textColourId, juce::Colours::blue);
  sidechainLabel.setFont(juce::Font(14.0f, juce::Font::bold));

  addAndMakeVisible(mainLabel);
  mainLabel.setText("Main Signal: 0.0°", juce::dontSendNotification);
  mainLabel.setJustificationType(juce::Justification::centred);
  mainLabel.setColour(juce::Label::textColourId, juce::Colours::orange);
  mainLabel.setFont(juce::Font(14.0f, juce::Font::bold));

  addAndMakeVisible(phaseDifferenceLabel);
  phaseDifferenceLabel.setText("Phase Difference: 0.0°", juce::dontSendNotification);
  phaseDifferenceLabel.setJustificationType(juce::Justification::centred);
  phaseDifferenceLabel.setFont(juce::Font(18.0f, juce::Font::bold));

  setSize(500, 450);

  startTimerHz(30); // Update display at 30 Hz
}

BetterPhaseAudioProcessorEditor::~BetterPhaseAudioProcessorEditor()
{
  stopTimer();
}

void BetterPhaseAudioProcessorEditor::paint(juce::Graphics &g)
{
  g.fillAll(juce::Colour(0xff1a1a1a));

  // Title
  g.setColour(juce::Colours::white);
  g.setFont(juce::Font(28.0f, juce::Font::bold));
  g.drawText("BetterPhase", getLocalBounds().removeFromTop(50), juce::Justification::centred);

  // Instructions
  g.setColour(juce::Colours::lightgrey);
  g.setFont(juce::Font(12.0f));
  g.drawText("Route your reference track to the sidechain input",
             getLocalBounds().removeFromBottom(30),
             juce::Justification::centred);
}

void BetterPhaseAudioProcessorEditor::resized()
{
  auto bounds = getLocalBounds();
  bounds.removeFromTop(60);    // Title space
  bounds.removeFromBottom(40); // Instructions space

  // Phase display (large central area)
  auto displayBounds = bounds.removeFromTop(300);
  phaseDisplay.setBounds(displayBounds.reduced(20));

  // Labels
  bounds.removeFromTop(10); // Spacing
  phaseDifferenceLabel.setBounds(bounds.removeFromTop(30).reduced(20, 0));
  bounds.removeFromTop(10); // Spacing
  mainLabel.setBounds(bounds.removeFromTop(25).reduced(20, 0));
  sidechainLabel.setBounds(bounds.removeFromTop(25).reduced(20, 0));
}

void BetterPhaseAudioProcessorEditor::timerCallback()
{
  // Update display with current phase values
  float sidechainPhase = audioProcessor.getSidechainSignalPhase();
  float mainPhase = audioProcessor.getMainSignalPhase();
  float phaseDiff = audioProcessor.getPhaseDifferenceDegrees();

  phaseDisplay.setPhases(sidechainPhase, mainPhase);

  sidechainLabel.setText("Sidechain (Reference): " + juce::String(sidechainPhase, 1) + "°",
                         juce::dontSendNotification);

  mainLabel.setText("Main Signal: " + juce::String(mainPhase, 1) + "°",
                    juce::dontSendNotification);

  phaseDifferenceLabel.setText("Phase Difference: " + juce::String(phaseDiff, 1) + "°",
                               juce::dontSendNotification);
}