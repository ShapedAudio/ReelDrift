cmake_minimum_required(VERSION 3.22)
project(ReelDrift VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(REELDRIFT_BUILD_TESTS "Build ReelDrift DSP unit tests" ON)
option(REELDRIFT_COPY_AFTER_BUILD "Copy built plugin bundles to ~/Library/Audio/Plug-Ins" ON)
option(REELDRIFT_ENABLE_LTO "Enable link-time optimization for Release builds" ON)

add_subdirectory(JUCE)

if(APPLE)
    set(REELDRIFT_FORMATS VST3 AU)
else()
    set(REELDRIFT_FORMATS VST3)
endif()

juce_add_plugin(ReelDrift
    COMPANY_NAME "Shaped Audio"
    BUNDLE_ID "com.shapedaudio.ReelDrift"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD ${REELDRIFT_COPY_AFTER_BUILD}
    PLUGIN_MANUFACTURER_CODE Shpd
    PLUGIN_CODE Rldr
    FORMATS ${REELDRIFT_FORMATS}
    PRODUCT_NAME "ReelDrift"
)

target_sources(ReelDrift
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
)

target_compile_definitions(ReelDrift
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(ReelDrift
    PUBLIC
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)

if(REELDRIFT_ENABLE_LTO)
    target_link_libraries(ReelDrift PUBLIC juce::juce_recommended_lto_flags)
endif()

if(REELDRIFT_BUILD_TESTS)
    enable_testing()

    add_executable(ReelDriftTests
        tests/ReelDriftTests.cpp
    )

    target_include_directories(ReelDriftTests
        PRIVATE
            src
    )

    target_link_libraries(ReelDriftTests
        PRIVATE
            ReelDrift
            juce::juce_recommended_config_flags
            juce::juce_recommended_warning_flags
    )

    if(REELDRIFT_ENABLE_LTO)
        target_link_libraries(ReelDriftTests PRIVATE juce::juce_recommended_lto_flags)
    endif()

    add_test(NAME ReelDriftDSPTests COMMAND ReelDriftTests)
endif()
