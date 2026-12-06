cmake_minimum_required(VERSION 3.22)

if(APPLE AND NOT DEFINED CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "macOS Universal Binary architectures")
endif()
if(APPLE AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS deployment target")
endif()

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>" CACHE STRING "Static MSVC runtime")
endif()

project(DonKeySalsaPerc VERSION 1.4.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options($<$<CXX_COMPILER_ID:MSVC>:/utf-8>)

option(DONKEY_BUILD_TESTS "Build automated C++ DSP & sampler unit tests" ON)
set(DONKEY_JUCE_DIR "" CACHE PATH "Optional path to a pre-downloaded JUCE checkout")

if(DONKEY_JUCE_DIR AND EXISTS "${DONKEY_JUCE_DIR}/CMakeLists.txt")
    add_subdirectory("${DONKEY_JUCE_DIR}" JUCE EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 9.0.6
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

file(GLOB_RECURSE DONKEY_SAMPLE_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/assets/samples/*.wav"
)

if(NOT DONKEY_SAMPLE_FILES)
    message(FATAL_ERROR "No WAV files found in assets/samples/. Run: python3 scripts/fetch_samples.py")
endif()

set(DONKEY_BRANDING_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/assets/branding/don-key-icon-256.png"
    "${CMAKE_CURRENT_SOURCE_DIR}/assets/branding/salsa-studio-bg.jpg"
    "${CMAKE_CURRENT_SOURCE_DIR}/assets/branding/CREDITS.txt"
)

juce_add_binary_data(DonKeySalsaSamples
    NAMESPACE DonKeySamples
    SOURCES ${DONKEY_SAMPLE_FILES} ${DONKEY_BRANDING_FILES}
)
set_target_properties(DonKeySalsaSamples PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

if(APPLE)
    set(DONKEY_PLUGIN_FORMATS VST3 AU Standalone)
else()
    set(DONKEY_PLUGIN_FORMATS VST3 Standalone)
endif()

juce_add_plugin(DonKeySalsaPerc
    COMPANY_NAME "Don Key Plugins"
    COMPANY_WEBSITE "https://github.com/manueljcamargop/donkey-salsa-perc"
    BUNDLE_ID "com.donkeyplugins.salsaperc"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE DnKy
    PLUGIN_CODE DkSp
    FORMATS ${DONKEY_PLUGIN_FORMATS}
    PRODUCT_NAME "Don Key Salsa Perc"
    VST3_CATEGORIES "Instrument|Drum"
    AU_MAIN_TYPE "kAudioUnitType_MusicDevice"
)

target_sources(DonKeySalsaPerc PRIVATE
    src/PadDefinitions.h
    src/SamplerEngine.h
    src/SamplerEngine.cpp
    src/GrooveSequencer.h
    src/GrooveSequencer.cpp
    src/PluginProcessor.h
    src/PluginProcessor.cpp
    src/PluginEditor.h
    src/PluginEditor.cpp
    src/AboutPanel.h
    src/AboutPanel.cpp
    src/SalsaLookAndFeel.h
)

target_compile_definitions(DonKeySalsaPerc PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(DonKeySalsaPerc
    PRIVATE
        DonKeySalsaSamples
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        $<$<PLATFORM_ID:Darwin>:juce::juce_recommended_lto_flags>
        juce::juce_recommended_warning_flags
)

if(DONKEY_BUILD_TESTS)
    juce_add_console_app(DonKeySalsaTests
        PRODUCT_NAME "Don Key Salsa Perc Tests"
    )

    target_sources(DonKeySalsaTests PRIVATE
        src/PadDefinitions.h
        src/SamplerEngine.h
        src/SamplerEngine.cpp
        src/GrooveSequencer.h
        src/GrooveSequencer.cpp
        tests/SamplerTests.cpp
    )

    target_compile_definitions(DonKeySalsaTests PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
    )

    target_link_libraries(DonKeySalsaTests
        PRIVATE
            DonKeySalsaSamples
            juce::juce_audio_basics
            juce::juce_audio_formats
            juce::juce_audio_processors
            juce::juce_dsp
        PUBLIC
            juce::juce_recommended_config_flags
            juce::juce_recommended_warning_flags
    )

    enable_testing()
    add_test(NAME SamplerAndGrooveTests COMMAND DonKeySalsaTests)
endif()
