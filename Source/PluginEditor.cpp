/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
EnvelopedSineGUIAudioProcessorEditor::EnvelopedSineGUIAudioProcessorEditor (EnvelopedSineGUIAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
    freqSliderAttachment(audioProcessor.apvts, "freq", freqSlider),
    gainSliderAttachment(audioProcessor.apvts, "gain", gainSlider),
    muteButtonAttachment(audioProcessor.apvts, "mute", muteButton)
{
    freqSlider.setRange(60, 12000, 0.1);
    freqSlider.setSkewFactor(0.25);
    addAndMakeVisible(&freqSlider);
    
    gainSlider.setRange(0, 1, 0.01);
    addAndMakeVisible(&gainSlider);
    
    freqLabel.setText("Frequecny", juce::dontSendNotification);
    gainLabel.setText("Gain", juce::dontSendNotification);
    
    muteButton.setButtonText("Mute");
    muteButton.changeWidthToFitText();
    addAndMakeVisible(&muteButton);
    
    freqLabel.attachToComponent(&freqSlider, true);
    gainLabel.attachToComponent(&gainSlider, true);
    
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);
}

EnvelopedSineGUIAudioProcessorEditor::~EnvelopedSineGUIAudioProcessorEditor()
{
}

//==============================================================================
void EnvelopedSineGUIAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("Enveloped Sine Generator", getLocalBounds(), juce::Justification::centredTop, 1);
}

void EnvelopedSineGUIAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    
    freqSlider.setBounds(125, 50, 200, 25);
    gainSlider.setBounds(125, 75, 200, 25);
    
    muteButton.setBounds(125, 100, 100, 50);
}
