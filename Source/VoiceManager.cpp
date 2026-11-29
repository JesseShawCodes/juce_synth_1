/*
  ==============================================================================

    VoiceManager.cpp
    Created: 28 Nov 2026 1:29:31pm
    Author:  C9M7JF

  ==============================================================================
*/

#include "VoiceManager.h"

void VoiceManager::prepareToPlay(double sampleRate)
{
    for (auto& voice : voices)
    {
        voice.prepareToPlay(sampleRate);
    }
}

void VoiceManager::noteOn(int midiNote)
{
    voices[nextVoiceIndex].noteOn(midiNote);
    
    nextVoiceIndex = (nextVoiceIndex + 1) % maxVoices;
}

void VoiceManager::noteOff()
{
    for (auto& voice : voices)
    {
        voice.noteOff();
    }
}

float VoiceManager::getNextSample()
{
    float outputSample = 0.0f;
    
    for (auto& voice : voices)
    {
        outputSample += voice.getNextSample();
    }
    
    return outputSample;
}
