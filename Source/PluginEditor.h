#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class WirollVoxOneAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit WirollVoxOneAudioProcessorEditor(WirollVoxOneAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    WirollVoxOneAudioProcessor& processor;
    juce::OwnedArray<juce::Slider> sliders;
    juce::OwnedArray<juce::Label> labels;
    std::vector<std::unique_ptr<Attachment>> attachments;
    void addControl(const juce::String& id, const juce::String& label);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WirollVoxOneAudioProcessorEditor)
};
