cmake_minimum_required(VERSION 3.24)
project(Basic-Tremolo VERSION 0.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_XCODE_GENERATE_SCHEME OFF)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CPM_DOWNLOAD_VERSION 0.40.2)
set(CPM_DOWNLOAD_LOCATION "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_DOWNLOAD_VERSION}.cmake")

if (NOT EXISTS ${CPM_DOWNLOAD_LOCATION})
    message(STATUS "Downloading CPM.cmake to ${CPM_DOWNLOAD_LOCATION}")
    file(
            DOWNLOAD
            https://github.com/cpm-cmake/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake
            ${CPM_DOWNLOAD_LOCATION}
    )
endif ()

include(${CPM_DOWNLOAD_LOCATION})

CPMAddPackage(
        NAME juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
)

set(SourceFiles
        src/Tremolo/PluginProcessor.cpp
        src/Tremolo/PluginProcessor.h
        src/Tremolo/PluginEditor.cpp
        src/Tremolo/PluginEditor.h
        src/Tremolo/Tremolo.h
        src/Tremolo/Parameters.cpp
        src/Tremolo/Parameters.h
        src/Tremolo/BypassTransitionSmoother.h
)

juce_add_plugin(${PROJECT_NAME}
        COMPANY_NAME TheOakTree
        IS_SYNTH FALSE
        NEEDS_MIDI_INPUT FALSE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS FALSE
        JUCE_VST3_CAN_REPLACE_VST2 FALSE
        COPY_PLUGIN_AFTER_BUILD FALSE
        PLUGIN_MANUFACTURER_CODE Oaks
        PLUGIN_CODE Trml
        FORMATS VST3 AU Standalone
        PRODUCT_NAME "Basic-Tremolo"
)

target_sources(${PROJECT_NAME} PRIVATE ${SourceFiles})
#target_precompile_headers(${PROJECT_NAME}
#        PRIVATE
#        $<$<COMPILE_LANGUAGE:CXX,OBJCXX>:${CMAKE_CURRENT_SOURCE_DIR}/src/tpch.h>
#)
juce_generate_juce_header(${PROJECT_NAME})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SourceFiles})

target_compile_definitions(${PROJECT_NAME}
        PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(${PROJECT_NAME}
        PUBLIC
        juce::juce_analytics
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_processors
        juce::juce_core
        juce::juce_data_structures
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
