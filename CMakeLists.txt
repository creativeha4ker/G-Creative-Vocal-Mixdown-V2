cmake_minimum_required(VERSION 3.22)
project(GCreativeVocalMixdown VERSION 2.0.0)
include(FetchContent)
FetchContent_Declare(JUCE
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.6
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)
juce_add_plugin(GCreativeVocalMixdown
  COMPANY_NAME "G-Creative"
  BUNDLE_ID com.gcreative.vocalmixdown
  PLUGIN_MANUFACTURER_CODE GCre
  PLUGIN_CODE Gcvm
  FORMATS VST3 Standalone
  PRODUCT_NAME "G-Creative Vocal Mixdown"
  IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE
  COPY_PLUGIN_AFTER_BUILD FALSE)
juce_generate_juce_header(GCreativeVocalMixdown)
target_sources(GCreativeVocalMixdown PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_features(GCreativeVocalMixdown PRIVATE cxx_std_17)
target_compile_definitions(GCreativeVocalMixdown PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(GCreativeVocalMixdown PRIVATE juce::juce_audio_utils juce::juce_dsp
  PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)
