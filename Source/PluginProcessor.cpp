#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>
#include <memory>

static juce::AudioProcessorValueTreeState::ParameterLayout makeParams()
{
    using P = juce::AudioParameterFloat;
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    auto add = [&p](const char* id, const char* name, float lo, float hi, float def, const char* unit = "") {
        p.add(std::make_unique<P>(juce::ParameterID{id, 1}, name,
            juce::NormalisableRange<float>(lo, hi), def, juce::AudioParameterFloatAttributes().withLabel(unit)));
    };
    p.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"profile", 1}, "Vocal Profile", juce::StringArray{"Lead Vocal", "Choir"}, 0));
    add("input", "Input", -18, 18, 0, "dB");
    add("gate", "Gate", -80, -20, -60, "dB");
    add("lowcut", "Low Cut", 40, 180, 80, "Hz");
    add("body", "Body", -6, 6, 0, "dB");
    add("presence", "Presence", -6, 8, 2, "dB");
    add("air", "Air", -6, 8, 1, "dB");
    add("deess", "De-Esser", 0, 100, 35, "%");
    add("comp", "Compression", 0, 100, 45, "%");
    add("drive", "Warmth", 0, 100, 12, "%");
    add("reverb", "Reverb", 0, 100, 12, "%");
    add("delay", "Delay", 0, 100, 0, "%");
    add("width", "Width", 0, 150, 100, "%");
    add("output", "Output", -18, 6, -1, "dB");
    add("mix", "Wet", 0, 100, 100, "%");
    return p;
}

GCreativeVocalMixdownAudioProcessor::GCreativeVocalMixdownAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      params(*this, nullptr, "PARAMETERS", makeParams())
{
}
const juce::String GCreativeVocalMixdownAudioProcessor::getName() const { return "G-Creative Vocal Mixdown"; }
bool GCreativeVocalMixdownAudioProcessor::acceptsMidi() const { return false; }
bool GCreativeVocalMixdownAudioProcessor::producesMidi() const { return false; }
bool GCreativeVocalMixdownAudioProcessor::isMidiEffect() const { return false; }
double GCreativeVocalMixdownAudioProcessor::getTailLengthSeconds() const { return 2.5; }
int GCreativeVocalMixdownAudioProcessor::getNumPrograms() { return 1; }
int GCreativeVocalMixdownAudioProcessor::getCurrentProgram() { return 0; }
void GCreativeVocalMixdownAudioProcessor::setCurrentProgram(int) {}
const juce::String GCreativeVocalMixdownAudioProcessor::getProgramName(int) { return {}; }
void GCreativeVocalMixdownAudioProcessor::changeProgramName(int, const juce::String&) {}
void GCreativeVocalMixdownAudioProcessor::prepareToPlay(double sr, int)
{
    sampleRate = sr;
    gateEnv = 0.0f; compEnv = 0.0f;
    delayBuffer.setSize(2, juce::jmax(1, (int)sr * 2));
    delayBuffer.clear(); delayWrite = 0;
    lowState[0] = lowState[1] = 0.0f;
    prevSample[0] = prevSample[1] = 0.0f;
}
void GCreativeVocalMixdownAudioProcessor::releaseResources() {}
bool GCreativeVocalMixdownAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    auto in = layouts.getMainInputChannelSet(); auto out = layouts.getMainOutputChannelSet();
    return in == out && (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo());
}

void GCreativeVocalMixdownAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = buffer.getNumChannels(), samples = buffer.getNumSamples();
    auto v = [this](const char* id) { return params.getRawParameterValue(id)->load(); };
    const float inGain = juce::Decibels::decibelsToGain(v("input"));
    const float outGain = juce::Decibels::decibelsToGain(v("output"));
    const float gateThreshold = juce::Decibels::decibelsToGain(v("gate"));
    const float gateAmount = juce::jlimit(0.0f, 1.0f, (v("gate") + 80.0f) / 60.0f);
    const float lowHz = v("lowcut");
    const float hpA = std::exp(-2.0f * juce::MathConstants<float>::pi * lowHz / (float)sampleRate);
    const float body = juce::Decibels::decibelsToGain(v("body"));
    const float presence = juce::Decibels::decibelsToGain(v("presence"));
    const float air = juce::Decibels::decibelsToGain(v("air"));
    const float comp = v("comp") / 100.0f;
    const float drive = 1.0f + v("drive") * 0.025f;
    const float deess = v("deess") / 100.0f;
    const float wet = v("mix") / 100.0f;
    const float width = v("width") / 100.0f;
    const float rev = v("reverb") / 100.0f;
    const float del = v("delay") / 100.0f;
    const int delaySamples = juce::jlimit(1, delayBuffer.getNumSamples()-1, (int)(sampleRate * 0.28));
    for (int n = 0; n < samples; ++n)
    {
        float dryL = buffer.getSample(0,n), dryR = channels > 1 ? buffer.getSample(1,n) : dryL;
        float l = dryL * inGain, r = dryR * inGain;
        float mono = 0.5f * (std::abs(l) + std::abs(r));
        gateEnv = 0.995f * gateEnv + 0.005f * mono;
        float gate = gateEnv < gateThreshold ? (1.0f - gateAmount * 0.92f) : 1.0f;
        l *= gate; r *= gate;
        lowState[0] = (1.0f-hpA)*l + hpA*lowState[0];
        lowState[1] = (1.0f-hpA)*r + hpA*lowState[1];
        l -= lowState[0] * 0.92f; r -= lowState[1] * 0.92f;
        l *= body; r *= body;
        float prevL = prevSample[0], prevR = prevSample[1];
        float edgeL = l - prevL, edgeR = r - prevR;
        prevSample[0] = l; prevSample[1] = r;
        l += edgeL * (presence - 1.0f) * 1.8f + edgeL * (air - 1.0f) * 0.45f;
        r += edgeR * (presence - 1.0f) * 1.8f + edgeR * (air - 1.0f) * 0.45f;
        float sibilance = 0.5f * (std::abs(edgeL) + std::abs(edgeR));
        float essReduction = 1.0f - deess * juce::jlimit(0.0f, 0.65f, sibilance * 2.5f);
        l *= essReduction; r *= essReduction;
        float level = 0.5f * (std::abs(l) + std::abs(r));
        float coeff = level > compEnv ? 0.18f : 0.003f;
        compEnv += coeff * (level - compEnv);
        float reduction = 1.0f / (1.0f + comp * juce::jmax(0.0f, compEnv - 0.12f) * 7.0f);
        l *= reduction; r *= reduction;
        l = std::tanh(l * drive) / std::tanh(drive);
        r = std::tanh(r * drive) / std::tanh(drive);
        float dl = delayBuffer.getSample(0, (delayWrite + delayBuffer.getNumSamples() - delaySamples) % delayBuffer.getNumSamples());
        float dr = delayBuffer.getSample(1, (delayWrite + delayBuffer.getNumSamples() - delaySamples) % delayBuffer.getNumSamples());
        float ambienceL = dl * (0.35f * del + 0.18f * rev);
        float ambienceR = dr * (0.35f * del + 0.18f * rev);
        delayBuffer.setSample(0, delayWrite, l + dl * (0.12f + rev * 0.18f));
        delayBuffer.setSample(1, delayWrite, r + dr * (0.12f + rev * 0.18f));
        delayWrite = (delayWrite + 1) % delayBuffer.getNumSamples();
        l += ambienceL; r += ambienceR;
        float mid = 0.5f * (l+r), side = 0.5f * (l-r) * width;
        l = mid + side; r = mid - side;
        l = juce::jlimit(-0.98f, 0.98f, l * outGain);
        r = juce::jlimit(-0.98f, 0.98f, r * outGain);
        buffer.setSample(0,n, dryL * (1.0f-wet) + l * wet);
        if (channels > 1) buffer.setSample(1,n, dryR * (1.0f-wet) + r * wet);
    }
}
bool GCreativeVocalMixdownAudioProcessor::hasEditor() const { return true; }
juce::AudioProcessorEditor* GCreativeVocalMixdownAudioProcessor::createEditor() { return new GCreativeVocalMixdownAudioProcessorEditor(*this); }
void GCreativeVocalMixdownAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto s=params.copyState(); std::unique_ptr<juce::XmlElement> xml(s.createXml()); copyXmlToBinary(*xml,dest);
}
void GCreativeVocalMixdownAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data,size));
    if(xml && xml->hasTagName(params.state.getType())) params.replaceState(juce::ValueTree::fromXml(*xml));
}
void GCreativeVocalMixdownAudioProcessor::applyAutoMix()
{
    auto set = [this](const char* id, float value) {
        if (auto* parameter = params.getParameter(id))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
    };
    const bool choir = params.getRawParameterValue("profile")->load() >= 0.5f;
    if (choir) {
        set("input", 0.0f); set("gate", -68.0f); set("lowcut", 105.0f);
        set("body", -0.5f); set("presence", 1.5f); set("air", 1.5f);
        set("deess", 32.0f); set("comp", 38.0f); set("drive", 6.0f);
        set("reverb", 24.0f); set("delay", 7.0f); set("width", 120.0f);
        set("output", -3.0f); set("mix", 100.0f);
    } else {
        set("input", 1.0f); set("gate", -60.0f); set("lowcut", 85.0f);
        set("body", 0.5f); set("presence", 3.5f); set("air", 2.0f);
        set("deess", 46.0f); set("comp", 55.0f); set("drive", 9.0f);
        set("reverb", 11.0f); set("delay", 3.0f); set("width", 100.0f);
        set("output", -2.0f); set("mix", 100.0f);
    }
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new GCreativeVocalMixdownAudioProcessor(); }
