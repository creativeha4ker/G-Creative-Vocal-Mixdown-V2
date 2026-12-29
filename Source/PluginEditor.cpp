#include "PluginProcessor.h"
#include "PluginEditor.h"

GCreativeVocalMixdownAudioProcessorEditor::GCreativeVocalMixdownAudioProcessorEditor(GCreativeVocalMixdownAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(760, 520);
    title.setText("G-CREATIVE  |  VOCAL MIXDOWN", juce::dontSendNotification);
    title.setJustificationType(juce::Justification::centredLeft);
    title.setFont(juce::Font(juce::FontOptions(24.0f, juce::Font::bold)));
    addAndMakeVisible(title);
    profileBox.addItem("LEAD VOCAL", 1);
    profileBox.addItem("CHOIR", 2);
    addAndMakeVisible(profileBox);
    profileAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(processor.params, "profile", profileBox);
    autoMix.setButtonText("AUTO MIX"); addAndMakeVisible(autoMix);
    autoMix.onClick = [this] { processor.applyAutoMix(); };
    const std::array<std::pair<const char*,const char*>,14> defs{{
        {"input","INPUT"},{"gate","GATE"},{"lowcut","LOW CUT"},{"body","BODY"},
        {"presence","PRESENCE"},{"air","AIR"},{"deess","DE-ESS"},{"comp","COMP"},
        {"drive","WARMTH"},{"reverb","REVERB"},{"delay","DELAY"},{"width","WIDTH"},
        {"output","OUTPUT"},{"mix","WET/DRY"}}};
    for (auto [id,name] : defs) {
        auto s=std::make_unique<juce::Slider>(); auto l=std::make_unique<juce::Label>();
        s->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle(juce::Slider::TextBoxBelow,false,64,20);
        l->setText(name,juce::dontSendNotification);
        l->setJustificationType(juce::Justification::centred);
        addAndMakeVisible(*s); addAndMakeVisible(*l);
        sliders.push_back(std::move(s)); labels.push_back(std::move(l));
        attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.params,id,*sliders.back()));
    }
}
void GCreativeVocalMixdownAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff10141d));
    g.setColour(juce::Colour(0xff1b2534)); g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(10),14.0f);
    g.setColour(juce::Colour(0xff39d6b2)); g.fillRoundedRectangle(juce::Rectangle<float>(24,82,712,3),1.5f);
    g.setColour(juce::Colours::white); g.setFont(13.0f);
    g.drawText("OFFLINE DSP  |  VST3  |  LEAD + CHOIR PROFILES",24,466,710,20,juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xffaebdca)); g.setFont(11.0f);
    g.drawText("Use one instance on the Lead Vocal track and another on the Choir bus.",24,490,710,16,juce::Justification::centredLeft);
}
void GCreativeVocalMixdownAudioProcessorEditor::resized()
{
    title.setBounds(24,18,430,48); profileBox.setBounds(460,24,150,38); autoMix.setBounds(620,22,116,42);
    const int cols=7, startX=24, startY=112;
    for (size_t i=0;i<sliders.size();++i) {
        int row=(int)i/cols, col=(int)i%cols, x=startX+col*102, y=startY+row*150;
        labels[i]->setBounds(x,y,96,24);
        sliders[i]->setBounds(x,y+24,96,112);
    }
}
