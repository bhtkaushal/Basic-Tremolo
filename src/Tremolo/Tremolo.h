#pragma once

#include "juce_dsp/juce_dsp.h"
#include <ranges>

namespace Tremolo {
    class Tremolo {
    public:
        bool isSmooth = true;
        float modulationDepth = 0.4f;
        enum class LfoWaveform: uint8_t {
            sine = 0,
            triangle,
        };

        Tremolo() {
            for (auto& lfo: lfos) {
                lfo.setFrequency(5.f, true);
            }
        }

        void prepare(const double sampleRate, const int expectedMaxFramesPerBlock) {
            const juce::dsp::ProcessSpec processSpec{
                .sampleRate = sampleRate,
                .maximumBlockSize = static_cast<juce::uint32>(expectedMaxFramesPerBlock),
                .numChannels = 1u,
            };
            for (auto &lfo: lfos) {
                lfo.prepare(processSpec);
            }
            lfoSmoother.reset(sampleRate, 0.025); // set the ramp length;
            modulationSmoother.reset(sampleRate, 0.025);
            modulationSmoother.setCurrentAndTargetValue(modulationDepth);
        }

        void setLfoWaveform(LfoWaveform waveform) {
            jassert(waveform == LfoWaveform::sine || waveform == LfoWaveform::triangle); //NOLINT
            lfoToSet = waveform;
        }

        void setModulationRate(float rateHz) {
            for (auto& lfo: lfos) {
                lfo.setFrequency(rateHz);
            }
        }

        void setModulationDepth(float depthValue) {
            modulationSmoother.setTargetValue(depthValue);
        }

        void process(juce::AudioBuffer<float> &buffer) noexcept {
            updateLfoWaveform();
            // for each frame
            for (const auto frameIndex: std::views::iota(0, buffer.getNumSamples())) {
                // generate the LFO value
                const auto lfoValue = getNextLfoValue();
                // calculate the modulation value
                modulationDepth = modulationSmoother.getNextValue();
                const auto modulationValue = (lfoValue * modulationDepth) + 1.f;
                // for each channel sample in the frame
                for (const auto channelIndex:
                    std::views::iota(0, buffer.getNumChannels())) {
                    // get the input sample
                    const auto inputSample = buffer.getSample(channelIndex, frameIndex);

                    //  modulate the sample
                    const auto outputSample = inputSample * modulationValue; // 0.1f * lfoValue; // test if LFO works;

                    // set the output sample
                    buffer.setSample(channelIndex, frameIndex, outputSample); //NOLINT
                    }
            }
        }

        void reset() noexcept {
            for (auto &lfo: lfos) {
                lfo.reset();
            }
        }

    private:
        // Helper methods/variables;
        // Auxiliary variables;
        LfoWaveform currentLfo = LfoWaveform::sine;
        LfoWaveform lfoToSet{};
        juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> lfoSmoother{0.f}; // init w/ initial-ramp amp.;
        juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> modulationSmoother{0.f};

        // Updating and if needed, applying the waveform;
        void updateLfoWaveform() {
            if (lfoToSet != currentLfo) {
                lfoSmoother.setCurrentAndTargetValue(getNextLfoValue());
                currentLfo = lfoToSet;
                lfoSmoother.setTargetValue(getNextLfoValue());
            }
        }

        // Fetching the next sample value as per the condition;
        float getNextLfoValue() {
            if (lfoSmoother.isSmoothing()) {
                return lfoSmoother.getNextValue();
            }
            return lfos[juce::toUnderlyingType(currentLfo)].processSample(0.f); //NOLINT
        }

        // Oscillators;
        static float triangle(float phase) {
            const float offsetPhase = phase - juce::MathConstants<float>::halfPi;
            const float ft = offsetPhase / juce::MathConstants<float>::twoPi;
            return (4.f * std::abs(ft - std::floor(ft + 0.5f))) - 1.f;
        }

        std::array<juce::dsp::Oscillator<float>, 2u> lfos{
            juce::dsp::Oscillator<float>{[](auto phase) { return std::sin(phase); }},
            juce::dsp::Oscillator<float>{triangle},
        };
    };
}