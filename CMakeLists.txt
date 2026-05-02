cmake_minimum_required(VERSION 3.22)
project(BandoneonVST VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)

find_package(Freetype REQUIRED)
foreach(_ft_dir ${FREETYPE_INCLUDE_DIRS})
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -I${_ft_dir}")
endforeach()

add_subdirectory(JUCE)
find_package(PkgConfig REQUIRED)
pkg_check_modules(FLUIDSYNTH REQUIRED fluidsynth)

juce_add_plugin(BandoneonVST
    PLUGIN_MANUFACTURER_CODE Nbnd
    PLUGIN_CODE Bndn
    FORMATS VST3
    PRODUCT_NAME "Bandoneon VST"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES "Instrument"
)

juce_add_binary_data(BandoneonAssets
    SOURCES Resources/teclados_recortado_balanceado.png
)

target_sources(BandoneonVST PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_include_directories(BandoneonVST PRIVATE Source ${FLUIDSYNTH_INCLUDE_DIRS})

target_compile_definitions(BandoneonVST PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(BandoneonVST PRIVATE
    juce::juce_audio_utils
    juce::juce_gui_extra
    ${FLUIDSYNTH_LIBRARIES}
    Freetype::Freetype
    BandoneonAssets
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
)
