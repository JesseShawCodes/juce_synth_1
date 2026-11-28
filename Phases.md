Synthesizer Project Roadmap

Project Goal

Build a synthesizer in C++ using JUCE, with the eventual goal of creating an AUv3 instrument that can be used in GarageBand and Logic Pro on iPad.

The project will progress from a basic standalone synthesizer to a more capable polyphonic instrument, eventually packaged as an AUv3 plugin.

Architecture Goals

The long-term goal is to keep the synthesizer engine independent of its application or plugin wrapper.

SynthEngine
├── Oscillator
├── Voice
├── VoiceManager
├── Envelope
├── Filter
├── LFO
└── Parameters

This will allow the same synthesis engine to power both a standalone application and an AUv3 plugin.

                 SynthEngine
                 /         \
                /           \
       Standalone App     AUv3 Extension
                              |
                         GarageBand

⸻

Phase 1 — Basic Sound Generation

Status: Complete

Establish the foundation of the synthesizer and understand JUCE’s audio processing lifecycle.

* [x]	Create a JUCE standalone application.
* [x]	Configure audio input/output.
* [x]	Implement prepareToPlay().
* [x]	Implement getNextAudioBlock().
* [x]	Understand sample rate and audio buffers.
* [x]	Create a basic sine wave oscillator.
* [x]	Generate a test tone.

Phase 1.5 — Basic Synth Voice

Status: Complete

Introduce the concept of a voice by combining an oscillator and amplitude envelope.

* [x]	Create a SynthVoice abstraction.
* [x]	Integrate the oscillator into SynthVoice.
* [x]	Implement an amplitude envelope.
* [x]	Implement basic attack and release behavior.
* [x]	Apply the envelope to the oscillator output.

⸻

Phase 2 — MIDI Input and Note Handling

Status: Complete

Connect MIDI input to the synthesizer so that external MIDI messages can control note playback.

Phase 2.1 — MIDI Note to Frequency

* [x]	Accept MIDI note numbers.
* [x]	Convert MIDI note numbers to frequencies.
* [x]	Update oscillator frequency when a note is triggered.

Phase 2.2 — MIDI Message Handling

* [x]	Handle MIDI Note On messages.
* [x]	Handle MIDI Note Off messages.
* [x]	Connect MIDI messages to SynthVoice.
* [x]	Remove hardcoded test-note playback.

Phase 2.3 — MIDI Device Input

* [x]	Discover available MIDI input devices.
* [x]	Open an available MIDI input device.
* [x]	Start MIDI input.
* [x]	Implement juce::MidiInputCallback.
* [x]	Route incoming MIDI messages to the synth.
* [x]	Trigger notes from an external MIDI source.
* [x]	Trigger envelope release when notes are released.

⸻

Phase 3 — Polyphony and Voice Management

Status: Not Started

Move from a single-voice synthesizer to a polyphonic instrument capable of playing multiple notes simultaneously.

Phase 3.1 — Multiple Voices

* [ ]	Create a collection of SynthVoice instances.
* [ ]	Introduce a VoiceManager abstraction.
* [ ]	Assign incoming MIDI notes to available voices.
* [ ]	Allow multiple notes to play simultaneously.
* [ ]	Mix the output of active voices.

Phase 3.2 — Note and Voice Management

* [ ]	Track which MIDI note is assigned to each voice.
* [ ]	Release the correct voice when a Note Off message arrives.
* [ ]	Handle repeated notes.
* [ ]	Implement basic voice allocation.
* [ ]	Establish a maximum polyphony limit.
* [ ]	Handle voice stealing when all voices are occupied.

Phase 3.3 — MIDI and Audio Thread Safety

* [ ]	Review the boundary between MIDI input callbacks and audio processing.
* [ ]	Introduce a thread-safe mechanism for communicating MIDI events to the audio thread.
* [ ]	Ensure voice state is updated safely during audio rendering.
* [ ]	Avoid unnecessary allocations and blocking operations in the audio callback.

⸻

Phase 4 — Subtractive Synthesis

Status: Not Started

Expand the sound-generation capabilities by introducing additional oscillator waveforms, filtering, and modulation.

Phase 4.1 — Oscillator Improvements

* [ ]	Implement sawtooth waveform.
* [ ]	Implement square waveform.
* [ ]	Support switching between waveforms.
* [ ]	Explore multiple oscillators per voice.
* [ ]	Add oscillator detuning.

Phase 4.2 — Filtering

* [ ]	Implement a low-pass filter.
* [ ]	Add adjustable filter cutoff.
* [ ]	Add resonance control.
* [ ]	Explore high-pass and band-pass filters.
* [ ]	Integrate filtering into the signal chain.

Phase 4.3 — Envelope Improvements

* [ ]	Expand the amplitude envelope to full ADSR.
* [ ]	Add adjustable attack, decay, sustain, and release.
* [ ]	Implement a dedicated filter envelope.
* [ ]	Connect filter envelope modulation to filter cutoff.

Phase 4.4 — Modulation

* [ ]	Implement an LFO.
* [ ]	Add adjustable LFO rate.
* [ ]	Add adjustable LFO depth.
* [ ]	Explore pitch and filter modulation.

⸻

Phase 5 — Synthesizer Engine and Interface

Status: Not Started

Refactor the standalone application into a more complete synthesizer with a reusable engine and an interactive interface.

* [ ]	Separate synthesis logic from the standalone application.
* [ ]	Establish a dedicated SynthEngine.
* [ ]	Define a parameter system for synthesizer controls.
* [ ]	Create a basic synthesizer interface.
* [ ]	Add controls for oscillator waveform and tuning.
* [ ]	Add envelope controls.
* [ ]	Add filter controls.
* [ ]	Add modulation controls.
* [ ]	Ensure UI parameter changes are communicated safely to the audio engine.

⸻

Phase 6 — AUv3 Plugin

Status: Not Started

Package the synthesizer engine as an AUv3 instrument using JUCE.

* [ ]	Configure the JUCE project for AUv3.
* [ ]	Implement the plugin processor.
* [ ]	Connect incoming host MIDI events to SynthEngine.
* [ ]	Route synthesizer output to the host audio buffer.
* [ ]	Expose synthesizer parameters to the host.
* [ ]	Implement plugin state saving and restoration.
* [ ]	Build and validate the AUv3 instrument.

⸻

Phase 7 — iPad and GarageBand Integration

Status: Not Started

Make the synthesizer available as an instrument in GarageBand and Logic Pro on iPad.

* [ ]	Configure an iOS/iPadOS build.
* [ ]	Test AUv3 installation and discovery.
* [ ]	Load the instrument in GarageBand.
* [ ]	Test MIDI input from GarageBand.
* [ ]	Verify audio output and parameter interaction.
* [ ]	Test in Logic Pro for iPad.
* [ ]	Refine the interface for touch interaction.

⸻

Long-Term Architecture

The intended audio processing flow:

MIDI Input
    |
    v
MIDI Event Handling
    |
    v
Voice Manager
    |
    +---- Voice 1
    |       |
    |    Oscillator
    |       |
    |    Envelope
    |
    +---- Voice 2
    |       |
    |    Oscillator
    |       |
    |    Envelope
    |
    +---- Voice N
            |
         Oscillator
            |
         Envelope
            |
            v
          Mixer
            |
            v
          Filter
            |
            v
       Audio Output

The goal is to build a reusable synthesis engine that can eventually be hosted by both a standalone JUCE application and an AUv3 plugin.
