cmake_minimum_required(VERSION 3.22)

project(BetterPhase VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)

# Add JUCE as a subdirectory (assumes JUCE is in a 'JUCE' folder)
add_subdirectory(ext/juce)

juce_add_plugin(BetterPhase
    COMPANY_NAME "YourCompany"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Manu
    PLUGIN_CODE Btp1
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "BetterPhase")

target_sources(BetterPhase
    PRIVATE
        PluginEditor.cpp
        PluginProcessor.cpp)

target_compile_definitions(BetterPhase
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(BetterPhase
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)