#include "PluginEditor.h"

WirollVoxOneAudioProcessorEditor::WirollVoxOneAudioProcessorEditor(WirollVoxOneAudioProcessor& p)
: AudioProcessorEditor(&p), processor(p)
{
    setSize(980,650);
    const std::pair<const char*,const char*> controls[] = {
        {"input","INPUT"},{"threshold","THRESHOLD"},{"ratio","RATIO"},{"attack","ATTACK"},{"release","RELEASE"},{"output","OUTPUT"},
        {"retune","RETUNE SPEED"},{"humanize","HUMANIZE"},{"sat","SATURATION"},{"harm","HARMONICS"},
        {"phoneMix","TELEPHONE"},{"chorusMix","CHORUS"},{"reverbMix","REVERB"},{"reverbSize","ROOM"},{"delayMix","DELAY"},{"delayTime","TIME ms"},
        {"delayFeedback","FEEDBACK"},{"deess","DE-ESSER"},{"lowCut","LOW CUT"},{"mix","GLOBAL MIX"},{"master","MASTER"}
    };
    for(auto& c:controls) addControl(c.first,c.second);
}

void WirollVoxOneAudioProcessorEditor::addControl(const juce::String& id,const juce::String& name)
{
    auto* s=sliders.add(new juce::Slider());
    s->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s->setTextBoxStyle(juce::Slider::TextBoxBelow,false,66,18);
    s->setColour(juce::Slider::rotarySliderFillColourId,juce::Colour(0xff9c65ff));
    s->setColour(juce::Slider::thumbColourId,juce::Colour(0xff39d9e6));
    addAndMakeVisible(s);
    auto* l=labels.add(new juce::Label()); l->setText(name,juce::dontSendNotification);
    l->setJustificationType(juce::Justification::centred); l->setColour(juce::Label::textColourId,juce::Colours::white);
    addAndMakeVisible(l);
    attachments.push_back(std::make_unique<Attachment>(processor.parameters,id,*s));
}

void WirollVoxOneAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff101019));
    g.setColour(juce::Colour(0xff9c65ff)); g.fillRoundedRectangle(16,14,getWidth()-32,76,14);
    g.setColour(juce::Colours::white); g.setFont(juce::Font(juce::FontOptions(29.0f,juce::Font::bold)));
    g.drawText("WIROLL VOX ONE",32,22,450,36,juce::Justification::left);
    g.setFont(juce::Font(13.0f)); g.setColour(juce::Colour(0xffd8d3e8));
    g.drawText("ALL-IN-ONE VOCAL SUITE  •  VST3  •  WIROLL SONG",34,59,500,20,juce::Justification::left);
    g.setColour(juce::Colour(0xff242432)); g.fillRoundedRectangle(16,104,getWidth()-32,getHeight()-120,14);
    g.setColour(juce::Colour(0xff39d9e6)); g.setFont(juce::Font(12.0f,juce::Font::bold));
    g.drawText("DYNAMICS",28,110,180,20,juce::Justification::left);
    g.drawText("PITCH / TONE",28,258,180,20,juce::Justification::left);
    g.drawText("COLOR / SPACE",28,406,180,20,juce::Justification::left);
    g.setColour(juce::Colour(0xff9b95aa)); g.setFont(11.0f);
    g.drawText("Module enable switches and advanced pitch correction are planned for the next engine build.",28,getHeight()-30,getWidth()-56,16,juce::Justification::centred);
}

void WirollVoxOneAudioProcessorEditor::resized()
{
    const int left=28, top=132, w=88, h=105, gap=20;
    for(int i=0;i<sliders.size();++i) {
        int row=i/8, col=i%8;
        int y=top+row*148;
        sliders[i]->setBounds(left+col*(w+gap),y,w,h);
        labels[i]->setBounds(left+col*(w+gap),y-20,w,18);
    }
}
