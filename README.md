# Basic-Tremolo

A real-time tremolo audio plugin built in C++20 with [JUCE](https://juce.com/) 8.0.4 and CMake w/ CPM 0.40.2, to understand DSP concepts such as Amplitude Modulation (AM), Low-Frequency Oscillation (LFO), and different waveforms.

## Overview

`Basic-Tremolo` modulates audio amplitude over time using an LFO inside the `Tremolo` namespace (`Tremolo::Tremolo`), paired with parameter definitions in `Tremolo::Parameters` and a `juce::AudioProcessor` subclass (`Tremolo::PluginProcessor`). It uses linear parameter smoothing (`juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear>`) for modulation depth and waveform transitions, and includes a `gainSmoother` member in the processor.

## Features

- **LFO Waveforms (`modulation.waveform`):** Switchable between **Sine** (`std::sin`) and **Triangle** (custom phase-shifted triangle function) oscillators built on `juce::dsp::Oscillator<float>`, with a 25 ms (`0.025 s`) `lfoSmoother` ramp when changing waveforms.
- **Modulation Rate (`modulation.rate`):** Adjustable LFO frequency from `0.1 Hz` to `20.0 Hz` (`0.01 Hz` step, `0.4` skew, default `5.0 Hz`).
- **Modulation Depth (`modulation.depth`):** Adjustable modulation depth from `0.1` to `1.0` (`0.01` step, default `0.4`), smoothed over `0.025 s` via `modulationSmoother`.
- **Output Gain (`outputGain`):** Gain parameter configured from `-12.0 dB` to `12.0 dB` (`0.1 dB` step, default `1.0 dB`).
- **Target Formats:** Configured via `juce_add_plugin` to build **VST3**, **AU**, and **Standalone** targets (`COPY_PLUGIN_AFTER_BUILD` is set to `FALSE` by default).

## Parameters

| Parameter ID | Display Name | Range / Options | Step / Skew | Default |
| :--- | :--- | :--- | :--- | :--- |
| `modulation.rate` | Modulation Rate | `0.1` – `20` `Hz` | step `0.01`, skew `0.4` | `5` `Hz` |
| `modulation.depth` | Modulation Depth | `0.1` – `1` | step `0.01`, skew `1` | `0.4` |
| `outputGain` | Gain | `-12` – `12` `dB` | step `0.1`, skew `1` | `1` `dB` |
| `modulation.waveform` | Waveforms | `Sine`, `Triangle` | Choice | `Sine` (index `0`) |

## Project Structure

```text
Basic-Tremolo/
├── CMakeLists.txt
└── src/
    └── Tremolo/
        ├── BypassTransitionSmoother.h
        ├── Parameters.h
        ├── Parameters.cpp
        ├── PluginEditor.h
        ├── PluginEditor.cpp
        ├── PluginProcessor.h
        ├── PluginProcessor.cpp
        └── Tremolo.h
