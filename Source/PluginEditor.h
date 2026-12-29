#pragma once
#include <JuceHeader.h>
#include <array>
#include <memory>
#include <utility>
#include <vector>
#include "PluginProcessor.h"
class GCreativeVocalMixdownAudioProcessorEditor : public juce::AudioProcessorEditor {
public:
 explicit GCreativeVocalMixdownAudioProcessorEditor(GCreativeVocalMixdownAudioProcessor&);
 void paint(juce::Graphics&) override;
 void resized() override;
private:
 GCreativeVocalMixdownAudioProcessor& processor;
 juce::Label title;
 juce::TextButton autoMix;
 juce::ComboBox profileBox;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> profileAttachment;
 std::vector<std::unique_ptr<juce::Slider>> sliders;
 std::vector<std::unique_ptr<juce::Label>> labels;
 std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
};
