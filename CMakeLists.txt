cmake_minimum_required(VERSION 3.22)
project(GoldenMetalZone VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4)
FetchContent_MakeAvailable(JUCE)

FetchContent_Declare(asiosdk
    GIT_REPOSITORY https://github.com/audiosdk/asio.git
    GIT_TAG master)
FetchContent_GetProperties(asiosdk)
if(NOT asiosdk_POPULATED)
    FetchContent_Populate(asiosdk)
endif()

juce_add_gui_app(GoldenMetalZone
    PRODUCT_NAME "Golden Metal Zone"
    COMPANY_NAME "Golden")

juce_generate_juce_header(GoldenMetalZone)

target_sources(GoldenMetalZone PRIVATE
    Source/Main.cpp
    Source/MainComponent.cpp
    Source/MainComponent.h
    Source/Theme.h
    Source/AmpProcessor.h
    Source/AmpProcessor.cpp
    Source/Effects.h
    Source/CabSim.h
    Source/CabSim.cpp
    Source/ToneSearch.h
    Source/Recorder.h)

target_compile_definitions(GoldenMetalZone PRIVATE
    JUCE_ASIO=1
    JUCE_WASAPI=1
    JUCE_DIRECTSOUND=0
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_APPLICATION_NAME_STRING="Golden Metal Zone"
    JUCE_APPLICATION_VERSION_STRING="1.0.0")

target_include_directories(GoldenMetalZone PRIVATE
    ${asiosdk_SOURCE_DIR}/common)

target_link_libraries(GoldenMetalZone PRIVATE
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_basics
    juce::juce_gui_extra
    juce::juce_graphics
    juce::juce_core
    juce::juce_events
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags)
