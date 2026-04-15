/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class EnvelopedSineGUIAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    EnvelopedSineGUIAudioProcessorEditor (EnvelopedSineGUIAudioProcessor&);
    ~EnvelopedSineGUIAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    EnvelopedSineGUIAudioProcessor& audioProcessor;
    
    juce::Label freqLabel;
    juce::Label gainLabel;
    
    juce::Slider freqSlider;
    juce::Slider gainSlider;
    
    juce::ToggleButton muteButton;
    
    juce::AudioProcessorValueTreeState::SliderAttachment freqSliderAttachment;
    juce::AudioProcessorValueTreeState::SliderAttachment gainSliderAttachment;
    
    juce::AudioProcessorValueTreeState::ButtonAttachment muteButtonAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EnvelopedSineGUIAudioProcessorEditor)
};
