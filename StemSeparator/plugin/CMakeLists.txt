cmake_minimum_required(VERSION 3.22)
project(StemSeparator VERSION 0.1.0 LANGUAGES C CXX OBJC OBJCXX)

set(CMAKE_CXX_STANDARD 17)
# keep JUCE symbols private, so they cannot clash with another JUCE copy in the same process
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_OBJCXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0")
# both architectures, so it also loads if Cubase runs under Rosetta
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")

set(JUCE_DIR "$ENV{HOME}/Library/Application Support/StemSeparator/JUCE" CACHE PATH "JUCE checkout")
add_subdirectory("${JUCE_DIR}" JUCE)

juce_add_plugin(StemSeparator
    PRODUCT_NAME "Stem Separator"
    COMPANY_NAME "Music Projects"
    PLUGIN_MANUFACTURER_CODE Mpro
    PLUGIN_CODE Stem
    FORMATS VST3 Standalone
    VST3_CATEGORIES Fx Tools
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(StemSeparator PRIVATE Source/Plugin.cpp)
target_compile_definitions(StemSeparator PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_DISPLAY_SPLASH_SCREEN=0)
target_link_libraries(StemSeparator
    PRIVATE juce::juce_audio_utils
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
