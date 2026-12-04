# WIROLL VOX ONE — source project (prototype 0.1)

This is an original JUCE-based VST3/Standalone project scaffold for Windows 11 and FL Studio.

## Important status
This source builds a real audio plugin with working compressor, gate, basic tone/telephone filtering, saturation, harmonic coloration, chorus, reverb, delay, de-esser approximation, limiter, input/output and global wet/dry controls.

**The AutoTune controls are currently UI/parameter placeholders, not a completed pitch-correction engine.** The present build does not yet perform Antares-grade real-time pitch correction. A robust vocal tuner needs a dedicated pitch detector, scale quantizer, formant-preserving pitch shifter, low-latency handling and extensive testing. This is intentionally disclosed rather than claiming a feature that is not implemented. The telephone and de-esser are also simplified first-pass DSP, not substitutes for a fully tuned commercial processor.

The GUI is a first functional prototype. Module on/off switches and key/scale selectors are saved as parameters but not all are surfaced in this first UI. Do not use this as a finished commercial release.

## Requirements
- Windows 11 64-bit
- Visual Studio 2022 with Desktop development with C++
- CMake 3.22+
- JUCE 8 (download from https://github.com/juce-framework/JUCE)

## Build VST3
1. Extract this folder.
2. Download JUCE 8 and put its folder in this project as `JUCE` (so `JUCE/CMakeLists.txt` exists).
3. Open x64 Native Tools Command Prompt for VS 2022.
4. Run from the project folder:

   cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
   cmake --build build --config Release

5. The VST3 bundle will be under:
   `build/WIROLL_VOX_ONE_artefacts/Release/VST3/WIROLL VOX ONE.vst3`
6. Copy that bundle to:
   `C:\Program Files\Common Files\VST3\`
7. In FL Studio: Options > Manage plugins > Find plugins.

## Parameter notes
- Compressor: Threshold (dB), Ratio, Attack (ms), Release (ms), Input (dB), Output (dB).
- Delay time is in milliseconds; feedback and wet mix are percentages.
- Reverb is a simple JUCE algorithmic reverb. It is not a clone of Valhalla.
- No Antares code, trademarks, presets or proprietary algorithms are included.

## Next development milestone
Implement a production-grade monophonic pitch correction engine (pitch detection + scale/key quantizer + formant-aware shifter), expose all module bypasses and key/scale controls, add oversampling and true stereo-safe routing, then test CPU/latency and validate in FL Studio.
