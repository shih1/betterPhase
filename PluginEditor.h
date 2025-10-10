#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class PhaseDisplay : public juce::Component
{
public:
  void setPhases(float sidechain, float main)
  {
    sidechainPhase = sidechain;
    mainPhase = main;
    repaint();
  }

  void paint(juce::Graphics &g) override
  {
    auto bounds = getLocalBounds().toFloat();
    auto centerX = bounds.getCentreX();
    auto centerY = bounds.getCentreY();
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.4f;

    // Draw circle
    g.setColour(juce::Colours::darkgrey);
    g.drawEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2, 2.0f);

    // Draw axis lines
    g.setColour(juce::Colours::grey.withAlpha(0.5f));
    g.drawLine(centerX - radius, centerY, centerX + radius, centerY, 1.0f);
    g.drawLine(centerX, centerY - radius, centerX, centerY + radius, 1.0f);

    // Draw degree markers
    g.setColour(juce::Colours::lightgrey);
    g.setFont(12.0f);
    g.drawText("0°", centerX + radius + 5, centerY - 10, 30, 20, juce::Justification::left);
    g.drawText("90°", centerX - 15, centerY - radius - 20, 30, 20, juce::Justification::centred);
    g.drawText("180°", centerX - radius - 35, centerY - 10, 30, 20, juce::Justification::right);
    g.drawText("-90°", centerX - 15, centerY + radius + 5, 30, 20, juce::Justification::centred);

    // Draw sidechain vector (reference at 0°)
    g.setColour(juce::Colours::blue);
    float scAngleRad = sidechainPhase * juce::MathConstants<float>::pi / 180.0f;
    float scX = centerX + radius * 0.8f * std::cos(scAngleRad - juce::MathConstants<float>::halfPi);
    float scY = centerY + radius * 0.8f * std::sin(scAngleRad - juce::MathConstants<float>::halfPi);
    g.drawLine(centerX, centerY, scX, scY, 3.0f);
    g.fillEllipse(scX - 5, scY - 5, 10, 10);

    // Draw main vector
    g.setColour(juce::Colours::orange);
    float mainAngleRad = mainPhase * juce::MathConstants<float>::pi / 180.0f;
    float mainX = centerX + radius * 0.8f * std::cos(mainAngleRad - juce::MathConstants<float>::halfPi);
    float mainY = centerY + radius * 0.8f * std::sin(mainAngleRad - juce::MathConstants<float>::halfPi);
    g.drawLine(centerX, centerY, mainX, mainY, 3.0f);
    g.fillEllipse(mainX - 5, mainY - 5, 10, 10);
  }

private:
  float sidechainPhase = 0.0f;
  float mainPhase = 0.0f;
};

class BetterPhaseAudioProcessorEditor : public juce::AudioProcessorEditor,
                                        private juce::Timer
{
public:
  BetterPhaseAudioProcessorEditor(BetterPhaseAudioProcessor &, juce::AudioProcessorValueTreeState &);
  ~BetterPhaseAudioProcessorEditor() override;

  void paint(juce::Graphics &) override;
  void resized() override;

private:
  void timerCallback() override;

  BetterPhaseAudioProcessor &audioProcessor;
  juce::AudioProcessorValueTreeState &valueTreeState;

  // UI Components
  PhaseDisplay phaseDisplay;
  juce::Label sidechainLabel;
  juce::Label mainLabel;
  juce::Label phaseDifferenceLabel;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BetterPhaseAudioProcessorEditor)
};