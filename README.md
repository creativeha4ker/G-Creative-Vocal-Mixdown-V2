# G-Creative Vocal Mixdown V2

A JUCE Windows audio-effect plugin project. GitHub Actions compiles the VST3 on a hosted Windows runner, so no local PC is required.

## Features
- Lead Vocal and Choir profile selector.
- AUTO MIX starting points for each profile.
- Editable input, gate, low cut, body, presence, air, de-esser, compression, warmth, ambience, width, output and wet/dry controls.
- Host-saved plugin settings.
- VST3 and Standalone build targets.

## Cloud build
1. Open the repository's Actions tab.
2. Select Windows VST3 Cloud Build.
3. Press Run workflow, or push a source change.
4. Open the completed run and download the artifact named G-Creative-Vocal-Mixdown-V2-Windows-VST3.
5. Extract the ZIP, install the .vst3 bundle in the DAW's VST3 plugin location, then rescan plugins.

The first build downloads JUCE 8.0.6 on the GitHub runner. Audio processing itself does not require internet.

## Using both profiles
This is an insert effect, not a two-input mixer. Put one instance on the lead-vocal track and select LEAD VOCAL. Put another instance on the choir bus and select CHOIR. Press AUTO MIX on each, then fine-tune by ear. Each instance stores its own settings.

## DSP limitations
The current version uses conventional lightweight DSP. AUTO MIX values are starting points, not guaranteed final mixes. It does not include neural source separation or automatic pitch correction. Gate, de-essing and compression are simplified processors.

## Licensing
JUCE licensing terms apply. Review them before distributing or selling compiled binaries.
