cmake_minimum_required(VERSION 3.16)
project(ZhuZh VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

message(STATUS "Downloading JUCE framework...")

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.8
    GIT_SHALLOW TRUE
)

set(FETCHCONTENT_QUIET OFF)
FetchContent_MakeAvailable(JUCE)

message(STATUS "JUCE loaded successfully")

juce_add_plugin(ZhuZh
    PRODUCT_NAME "жужжь"
    FORMATS VST3 AU
    VST3_CATEGORIES "Distortion"
    PLUGIN_MANUFACTURER_CODE "ZHJZ"
    PLUGIN_CODE "ZhZh"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

target_sources(ZhuZh PRIVATE
    Source/ZhuZhProcessor.cpp
    Source/ZhuZhEditor.cpp
    Source/ZhuZhPlugin.cpp
)

juce_add_binary_data(ZhuZhBinaryData
    HEADER_NAME "BinaryData.h"
    NAMESPACE "BinaryData"
    SOURCES Assets/design.jpg
)

target_compile_definitions(ZhuZh PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(ZhuZh PRIVATE
    ZhuZhBinaryData
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_core
    juce::juce_data_structures
    juce::juce_dsp
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_gui_extra
)
