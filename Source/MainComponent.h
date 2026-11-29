#pragma once

#include <JuceHeader.h>
#include "VoiceManager.h"

class MainComponent : public juce::AudioAppComponent, public juce::MidiInputCallback
{
public:
    //==============================================================================
    // Constructor and destructor
    // The constructor is called when the component is created
    // The destructor is called when the component is destroyed
    MainComponent();
    ~MainComponent() override;

    //==============================================================================
    // Audio callbacks
    // These are the functions that JUCE will call to get audio data
    // When the audio device is ready to play, JUCE will call prepareToPlay
    // When the audio device needs more data, JUCE will call getNextAudioBlock
    // When the audio device is stopped, JUCE will call releaseResources
    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    //==============================================================================
    // Paint and resize callbacks
    // These are the functions that JUCE will call to paint the component
    // and resize the component
    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    //==============================================================================
    // Your private member variables go here...
    void handleMidiMessage(const juce::MidiMessage& message);
    
    void handleIncomingMidiMessage(
        juce::MidiInput* source,
        const juce::MidiMessage& message) override;
    
    VoiceManager voiceManager;
    
    std::unique_ptr<juce::MidiInput> midiInput;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
