#pragma once
#include <JuceHeader.h>

class WirollVoxOneAudioProcessor : public juce::AudioProcessor
{
public:
    WirollVoxOneAudioProcessor();
    ~WirollVoxOneAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "WIROLL VOX ONE"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double get tailLengthSeconds() const override { return 5.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState parameters;

private:
    using APVTS = juce::AudioProcessorValueTreeState;
    juce::dsp::Compressor<float> compressor;
    juce::dsp::Reverb reverb;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delay { 192000 };
    juce::dsp::StateVariableTPTFilter<float> toneFilter;
    juce::dsp::Limiter<float> limiter;
    juce::dsp::Chorus<float> chorus;
    juce::AudioBuffer<float> dryBuffer;
    double sr = 44100.0;
    float env = 0.0f, gateGain = 1.0f, lfoPhase = 0.0f;
    float delayWrite = 0.0f;

    static APVTS::ParameterLayout createParameters();
    float get(const juce::String& id) const;
    void processToneAndTelephone(juce::AudioBuffer<float>& buffer);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WirollVoxOneAudioProcessor)
};
