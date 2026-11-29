#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

namespace Tremolo {
    struct Parameters {
        explicit Parameters(juce::AudioProcessor&);
        juce::AudioParameterFloat& rate;
        juce::AudioParameterFloat& depth;
        juce::AudioParameterFloat& gain;
        juce::AudioParameterChoice& waveform;
        JUCE_DECLARE_NON_COPYABLE(Parameters)
        JUCE_DECLARE_NON_MOVEABLE(Parameters)
    };
}
