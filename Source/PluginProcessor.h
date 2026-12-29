#pragma once
#include <JuceHeader.h>
class GCreativeVocalMixdownAudioProcessor : public juce::AudioProcessor {
public:
 GCreativeVocalMixdownAudioProcessor();
 const juce::String getName() const override;
 bool acceptsMidi() const override; bool producesMidi() const override; bool isMidiEffect() const override;
 double getTailLengthSeconds() const override;
 int getNumPrograms() override; int getCurrentProgram() override; void setCurrentProgram(int) override;
 const juce::String getProgramName(int) override; void changeProgramName(int,const juce::String&) override;
 void prepareToPlay(double,int) override; void releaseResources() override;
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 bool hasEditor() const override; juce::AudioProcessorEditor* createEditor() override;
 void getStateInformation(juce::MemoryBlock&) override; void setStateInformation(const void*,int) override;
 void applyAutoMix();
 juce::AudioProcessorValueTreeState params;
private:
 double sampleRate=44100.0;
 float gateEnv=0, compEnv=0, lowState[2]{0,0}, prevSample[2]{0,0};
 juce::AudioBuffer<float> delayBuffer;
 int delayWrite=0;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GCreativeVocalMixdownAudioProcessor)
};
