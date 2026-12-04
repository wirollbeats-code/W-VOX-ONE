cmake_minimum_required(VERSION 3.22)
project(WIROLL_VOX_ONE VERSION 0.1.0)

# Download JUCE 8 from https://github.com/juce-framework/JUCE
# Place the JUCE folder beside this project, or set JUCE_DIR to its location.
if(NOT DEFINED JUCE_DIR)
    set(JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/JUCE" CACHE PATH "Path to JUCE")
endif()
add_subdirectory("${JUCE_DIR}" JUCE)

juce_add_plugin(WIROLL_VOX_ONE
    COMPANY_NAME "Wiroll Song"
    BUNDLE_ID "com.wirollsong.voxone"
    PLUGIN_MANUFACTURER_CODE Wirl
    PLUGIN_CODE Wv01
    FORMATS VST3 Standalone
    PRODUCT_NAME "WIROLL VOX ONE"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(WIROLL_VOX_ONE)
target_sources(WIROLL_VOX_ONE PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_features(WIROLL_VOX_ONE PRIVATE cxx_std_17)
target_compile_definitions(WIROLL_VOX_ONE PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(WIROLL_VOX_ONE PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
git init
git add .
git commit -m "WIROLL VOX ONE initial release"
git branch -M main
git remote add origin https://github.com/TU-USUARIO/WIROLL-VOX-ONE.git
git push -u origin main