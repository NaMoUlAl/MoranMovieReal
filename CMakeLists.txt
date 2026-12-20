cmake_minimum_required(VERSION 3.22)

project(MoranMovie VERSION 0.1.0 LANGUAGES C CXX)

# Use the dynamic MSVC runtime to match the vcpkg x64-windows triplet.
if (MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(juce
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(juce)

juce_add_plugin(MoranMovie
    COMPANY_NAME "Moran Audio"
    BUNDLE_ID "com.moranaudio.moranmovie"
    PLUGIN_MANUFACTURER_CODE MrAn
    PLUGIN_CODE MrMv
    FORMATS VST3 Standalone
    PRODUCT_NAME "MoranMovie"
    DESCRIPTION "Video player plugin for DAWs"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_AUTO_MANIFEST FALSE
    VST3_CATEGORIES Fx
)

juce_generate_juce_header(MoranMovie)

target_sources(MoranMovie PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/VideoEngine.cpp
    Source/VideoEngine.h
)

# Find and link FFmpeg libraries
find_package(FFMPEG REQUIRED)

target_include_directories(MoranMovie PRIVATE
    ${FFMPEG_INCLUDE_DIRS}
)

target_link_directories(MoranMovie PRIVATE
    ${FFMPEG_LIBRARY_DIRS}
)

target_link_libraries(MoranMovie PRIVATE
    ${FFMPEG_LIBRARIES}
)

target_compile_definitions(MoranMovie PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(MoranMovie PRIVATE
    juce::juce_audio_utils
    juce::juce_gui_extra
    juce::juce_video
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Copy FFmpeg runtime DLLs beside the VST3 binary before generating its manifest.
add_custom_command(TARGET MoranMovie_VST3 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_BINARY_DIR}/vcpkg_installed/x64-windows/bin"
        "$<TARGET_FILE_DIR:MoranMovie_VST3>"
    COMMENT "Copying FFmpeg runtime DLLs beside MoranMovie VST3"
    VERBATIM
)

# Generate the VST3 manifest after copying the runtime dependencies.
juce_enable_vst3_manifest_step(MoranMovie)
