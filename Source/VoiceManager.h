/*
  ==============================================================================

    VoiceManager.h
    Created: 28 Nov 2026 1:29:18pm
    Author:  C9M7JF

  ==============================================================================
*/

#pragma once

#include "SynthVoice.h"
#include <array>

class VoiceManager
{
public:
    static constexpr int maxVoices = 8;

    void prepareToPlay(double sampleRate);
        
    void noteOn(int midiNote);
    void noteOff();
    
    float getNextSample();
    
private:
    std::array<SynthVoice, maxVoices> voices;
    
    int nextVoiceIndex = 0;
};
