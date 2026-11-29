#include "Parameters.h"
#include <juce_audio_processors/juce_audio_processors.h>

namespace Tremolo {
    namespace {
        auto& addParameterToProcessor(juce::AudioProcessor& processor, auto parameter) {
            auto &parameterReference = *parameter;
            processor.addParameter(parameter.release());
            return parameterReference;
        }

        juce::AudioParameterFloat &createModulationRateParameter(juce::AudioProcessor &processor) {
            constexpr auto versionHint = 1;
            auto parameter = std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID{"modulation.rate", versionHint},
                "Modulation Rate",
                juce::NormalisableRange<float>{0.1f, 20.f, 0.01f, 0.4f},
                5.f,
                juce::AudioParameterFloatAttributes{}.withLabel("Hz")
            );
            return addParameterToProcessor(processor, std::move(parameter) );
        }

        juce::AudioParameterFloat &createModulationDepthParameter(juce::AudioProcessor &processor) {
            constexpr auto versionHint = 1;
            auto parameter = std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID {"modulation.depth", versionHint},
                "Modulation Depth",
                juce::NormalisableRange<float> {0.1f, 1.f, 0.01f, 1.f},
                0.4
                );
            return addParameterToProcessor(processor, std::move(parameter));
        }

        juce::AudioParameterFloat& createGainParameter(juce::AudioProcessor& processor) {
            constexpr auto versionHint = 1;
            auto parameter = std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"outputGain", versionHint},
            "Gain",
            juce::NormalisableRange<float>{-12.f, 12.f, 0.1f, 1.f},
            1.f,
            juce::AudioParameterFloatAttributes{}.withLabel("dB")
            );
            return addParameterToProcessor(processor, std::move(parameter));
        }

        juce::AudioParameterChoice& createWaveformToggle(juce::AudioProcessor& processor) {
            constexpr auto versionHint = 1;
            auto parameter = std::make_unique<juce::AudioParameterChoice>(
                juce::ParameterID {"modulation.waveform", versionHint},
                "Waveforms",
                juce::StringArray {"Sine", "Triangle"},
                0
            );
            return addParameterToProcessor(processor, std::move(parameter));
        }
    }


    Parameters::Parameters(juce::AudioProcessor &processor)
        : rate{createModulationRateParameter(processor)},
          depth{createModulationDepthParameter(processor)},
    gain(createGainParameter(processor)),
    waveform(createWaveformToggle(processor))
    {
    }
}
