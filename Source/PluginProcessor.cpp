#include "PluginProcessor.h"
#include "PluginEditor.h"

static juce::AudioProcessorValueTreeState::ParameterLayout makeLayout()
{
    using P = juce::AudioParameterFloat;
    using B = juce::AudioParameterBool;
    using C = juce::AudioParameterChoice;
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    auto addF = [&p](const char* id, const char* name, float lo, float hi, float def, float step=0.01f) {
        p.add(std::make_unique<P>(id, name, juce::NormalisableRange<float>(lo, hi, step), def));
    };
    auto addB = [&p](const char* id, const char* name, bool def) { p.add(std::make_unique<B>(id,name,def)); };
    addB("tuneOn","AutoTune",false);
    p.add(std::make_unique<C>("key","Key",juce::StringArray{"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"},0));
    p.add(std::make_unique<C>("scale","Scale",juce::StringArray{"Major","Minor"},1));
    addF("retune","Retune Speed",1,100,18,1);
    addF("humanize","Humanize",0,100,20,1);
    addB("compOn","Compressor",true);
    addF("threshold","Threshold",-60,0,-18,0.1f);
    addF("ratio","Ratio",1,20,3,0.1f);
    addF("attack","Attack",0.1f,100,10,0.1f);
    addF("release","Release",5,500,100,1);
    addF("input","Input",-24,24,0,0.1f);
    addF("output","Output",-24,24,0,0.1f);
    addB("gateOn","Gate",false); addF("gateThresh","Gate Threshold",-80,-10,-48,0.1f);
    addB("eqOn","Tone EQ",false); addF("lowCut","Low Cut",40,500,90,1);
    addB("deessOn","De-Esser",false); addF("deess","De-Esser Amount",0,100,35,1);
    addB("satOn","Saturation",false); addF("sat","Saturation",0,100,20,1);
    addB("harmOn","Harmonics",false); addF("harm","Harmonics",0,100,15,1);
    addB("phoneOn","Telephone",false); addF("phoneMix","Telephone Mix",0,100,100,1);
    addB("chorusOn","Chorus",false); addF("chorusMix","Chorus Mix",0,100,20,1);
    addB("reverbOn","Reverb",false); addF("reverbMix","Reverb Mix",0,100,18,1);
    addF("reverbSize","Reverb Size",0,100,45,1);
    addB("delayOn","Delay",false); addF("delayMix","Delay Mix",0,100,15,1);
    addF("delayTime","Delay Time",50,1200,350,1);
    addF("delayFeedback","Delay Feedback",0,90,25,1);
    addB("limiterOn","Limiter",true); addF("master","Master", -18, 12, 0, 0.1f);
    addF("mix","Global Dry Wet",0,100,100,1);
    return p;
}

WirollVoxOneAudioProcessor::WirollVoxOneAudioProcessor()
: AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true)
                                  .withOutput("Output",juce::AudioChannelSet::stereo(),true)),
  parameters(*this,nullptr,"PARAMETERS",makeLayout())
{
}

void WirollVoxOneAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32)samplesPerBlock, (juce::uint32)getTotalNumOutputChannels() };
    compressor.prepare(spec);
    compressor.setAttack(10.0f); compressor.setRelease(100.0f);
    reverb.prepare(spec);
    delay.prepare(spec); delay.setMaximumDelayInSamples((int)(sampleRate * 1.9));
    toneFilter.prepare(spec); toneFilter.setType(juce::dsp::StateVariableTPTFilterType::highpass);
    limiter.prepare(spec);
    chorus.prepare(spec); chorus.setRate(0.35f); chorus.setDepth(0.22f); chorus.setCentreDelay(10.0f); chorus.setFeedback(0.12f);
    dryBuffer.setSize(getTotalNumOutputChannels(), samplesPerBlock);
    env = 0; gateGain = 1;
}

void WirollVoxOneAudioProcessor::releaseResources() {}

float WirollVoxOneAudioProcessor::get(const juce::String& id) const
{
    if (auto* v = parameters.getRawParameterValue(id)) return v->load();
    return 0.0f;
}

void WirollVoxOneAudioProcessor::processToneAndTelephone(juce::AudioBuffer<float>& b)
{
    const bool phone = get("phoneOn") > 0.5f;
    const bool eq = get("eqOn") > 0.5f;
    toneFilter.setCutoffFrequency(phone ? 650.0f : get("lowCut"));
    for (int ch=0; ch<b.getNumChannels(); ++ch)
        for (int i=0; i<b.getNumSamples(); ++i) {
            float x=b.getSample(ch,i);
            if (eq || phone) x=toneFilter.processSample(ch,x);
            if (phone) {
                // Telephone band-pass approximation: high-pass plus soft upper-band emphasis.
                x = std::tanh(x * 2.2f);
                x *= 0.78f;
            }
            b.setSample(ch,i,x);
        }
}

void WirollVoxOneAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int n=buffer.getNumSamples(), chs=buffer.getNumChannels();
    dryBuffer.makeCopyOf(buffer,true);
    for (int ch=0; ch<chs; ++ch)
        for (int i=0;i<n;++i) buffer.setSample(ch,i,buffer.getSample(ch,i)*juce::Decibels::decibelsToGain(get("input")));

    if (get("gateOn") > .5f) {
        const float threshold=juce::Decibels::decibelsToGain(get("gateThresh"));
        for (int i=0;i<n;++i) {
            float peak=0; for(int c=0;c<chs;++c) peak=juce::jmax(peak,std::abs(buffer.getSample(c,i)));
            env = 0.995f*env + 0.005f*peak;
            float target=env>threshold ? 1.0f : 0.12f;
            gateGain += (target-gateGain)*(target>gateGain?0.08f:0.008f);
            for(int c=0;c<chs;++c) buffer.setSample(c,i,buffer.getSample(c,i)*gateGain);
        }
    }

    processToneAndTelephone(buffer);

    if (get("compOn") > .5f) {
        compressor.setThreshold(get("threshold"));
        compressor.setRatio(get("ratio"));
        compressor.setAttack(get("attack"));
        compressor.setRelease(get("release"));
        juce::dsp::AudioBlock<float> block(buffer);
        compressor.process(juce::dsp::ProcessContextReplacing<float>(block));
    }

    const float sat=get("sat")/100.0f;
    const float harm=get("harm")/100.0f;
    const bool satOn=get("satOn")>.5f, harmOn=get("harmOn")>.5f;
    if(satOn || harmOn)
        for(int c=0;c<chs;++c) for(int i=0;i<n;++i) {
            float x=buffer.getSample(c,i);
            if(satOn) x=juce::jmap(sat, x, std::tanh(x*(1.0f+sat*8.0f)));
            if(harmOn) x += harm*0.12f*std::sin(2.0f*juce::MathConstants<float>::pi*x);
            buffer.setSample(c,i,x);
        }

    if(get("chorusOn")>.5f) {
        chorus.setMix(juce::jlimit(0.0f,1.0f,get("chorusMix")/100.0f));
        juce::dsp::AudioBlock<float> block(buffer);
        chorus.process(juce::dsp::ProcessContextReplacing<float>(block));
    }

    if(get("reverbOn")>.5f) {
        juce::dsp::Reverb::Parameters rp;
        rp.roomSize=get("reverbSize")/100.0f; rp.damping=.55f; rp.wetLevel=get("reverbMix")/100.0f;
        rp.dryLevel=1.0f-rp.wetLevel; rp.width=1.0f;
        reverb.setParameters(rp);
        juce::dsp::AudioBlock<float> block(buffer);
        reverb.process(juce::dsp::ProcessContextReplacing<float>(block));
    }

    if(get("delayOn")>.5f) {
        const int delaySamples=juce::jlimit(1,(int)(sr*1.8), (int)(sr*get("delayTime")/1000.0f));
        const float fb=get("delayFeedback")/100.0f, wet=get("delayMix")/100.0f;
        for(int i=0;i<n;++i) for(int c=0;c<chs;++c) {
            delay.setDelay((float)delaySamples);
            float x=buffer.getSample(c,i), d=delay.popSample(c);
            delay.pushSample(c,x+d*fb);
            buffer.setSample(c,i,x*(1-wet)+d*wet);
        }
    }

    if(get("deessOn")>.5f) {
        const float amount=get("deess")/100.0f;
        for(int c=0;c<chs;++c) {
            float prev=0;
            for(int i=0;i<n;++i) {
                float x=buffer.getSample(c,i), high=x-prev; prev=x;
                buffer.setSample(c,i,x-high*amount*0.45f);
            }
        }
    }

    if(get("limiterOn")>.5f) {
        juce::dsp::AudioBlock<float> block(buffer);
        limiter.setThreshold(-1.0f); limiter.setRelease(80.0f);
        limiter.process(juce::dsp::ProcessContextReplacing<float>(block));
    }

    const float out=juce::Decibels::decibelsToGain(get("output")+get("master"));
    const float wet=get("mix")/100.0f;
    for(int c=0;c<chs;++c) for(int i=0;i<n;++i) {
        float processed=buffer.getSample(c,i)*out;
        buffer.setSample(c,i,dryBuffer.getSample(c,i)*(1.0f-wet)+processed*wet);
    }
}

void WirollVoxOneAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state=parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml,dest);
}
void WirollVoxOneAudioProcessor::setStateInformation(const void* data,int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data,size));
    if(xml && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessorEditor* WirollVoxOneAudioProcessor::createEditor(){ return new WirollVoxOneAudioProcessorEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new WirollVoxOneAudioProcessor(); }
