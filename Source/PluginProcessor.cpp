/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
EnvelopedSineGUIAudioProcessor::EnvelopedSineGUIAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
apvts(*this, nullptr, "Parameters", createParams())
{
}

EnvelopedSineGUIAudioProcessor::~EnvelopedSineGUIAudioProcessor()
{
}

juce::AudioProcessorValueTreeState::ParameterLayout EnvelopedSineGUIAudioProcessor::createParams()
{
    return
    {
        std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"freq", 1}, "Frequency", 60.0f, 12000.0f, 440.0f),
        std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"gain", 2}, "Gain", 0.0f, 1.0f, 0.5f),
        std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"mute", 3}, "Mute", false)
    };
}

//==============================================================================
const juce::String EnvelopedSineGUIAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool EnvelopedSineGUIAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool EnvelopedSineGUIAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool EnvelopedSineGUIAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double EnvelopedSineGUIAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int EnvelopedSineGUIAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int EnvelopedSineGUIAudioProcessor::getCurrentProgram()
{
    return 0;
}

void EnvelopedSineGUIAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String EnvelopedSineGUIAudioProcessor::getProgramName (int index)
{
    return {};
}

void EnvelopedSineGUIAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void EnvelopedSineGUIAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    
    samplingRate = sampleRate;
    blockSize = samplesPerBlock;
}

void EnvelopedSineGUIAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool EnvelopedSineGUIAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void EnvelopedSineGUIAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    genSineWave(buffer);
    applyEnvRamp(buffer);
}

void EnvelopedSineGUIAudioProcessor::genSineWave(juce::AudioBuffer<float> &buffer) {
    auto *freqParam = apvts.getRawParameterValue("freq");
    auto *gainParam = apvts.getRawParameterValue("gain");
    auto *muteParam = apvts.getRawParameterValue("mute");
    
    auto freq = freqParam->load();
    auto gain = gainParam->load();
    auto mute = muteParam->load();
    
    if (mute) {
        gain = 0.0f;
    }
    
    for (int channel = 0; channel < buffer.getNumChannels(); channel++) {
        auto* channelData = buffer.getWritePointer(channel);
        
        for (int i = 0; i < blockSize; i++) {
            channelData[i] = gain * sinf(juce::MathConstants<float>::twoPi * freq / samplingRate * i + phase);
        }
    }
    
    phase += juce::MathConstants<float>::twoPi * freq / samplingRate * blockSize;
    while (phase >= juce::MathConstants<float>::twoPi) {
        phase -= juce::MathConstants<float>::twoPi;
    }
}

void EnvelopedSineGUIAudioProcessor::applyEnvRamp(juce::AudioBuffer<float> &buffer) {
    auto startEnv = env;
    
    for (int channel = 0; channel < buffer.getNumChannels(); channel++) {
        auto* channelData = buffer.getWritePointer(channel);
        env = startEnv;
        
        for (int i = 0; i < blockSize; i++) {
            channelData[i] *= env <= 0.5f ? 2 * env : 2 - 2 * env;
            env += 1 / samplingRate;
            
            if (env >= 1) {
                env -= 1;
            }
        }
    }
}

//==============================================================================
bool EnvelopedSineGUIAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* EnvelopedSineGUIAudioProcessor::createEditor()
{
    return new EnvelopedSineGUIAudioProcessorEditor (*this);
}

//==============================================================================
void EnvelopedSineGUIAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void EnvelopedSineGUIAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new EnvelopedSineGUIAudioProcessor();
}
