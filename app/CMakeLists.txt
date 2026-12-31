cmake_minimum_required(VERSION 3.13)

# Switify â€” standalone Borealis app (Phase 1).
# Build for Switch:  ..\build-app.ps1   (PLATFORM_SWITCH)
# Build for desktop: cmake -B build -G Ninja -DPLATFORM_DESKTOP=ON

set(BOREALIS_LIBRARY ${CMAKE_CURRENT_SOURCE_DIR}/../vendor/borealis/library)

project(Switify C CXX)
set(PLATFORM_SWITCH ON)
set(BRLS_UNITY_BUILD OFF)
add_compile_options(-mcpu=cortex-a78c+crypto -mtp=soft -ftls-model=local-exec -ffunction-sections -fdata-sections)
include_directories("$ENV{DEVKITPRO}/portlibs/switch2/include")
link_directories("$ENV{DEVKITPRO}/portlibs/switch2/lib")
set(CMAKE_CXX_STANDARD 20)
set(VERSION_MAJOR "0")
set(VERSION_MINOR "8")
set(VERSION_ALTER "0")
set(PROJECT_AUTHOR "HiroshiYamauchi")
set(PROJECT_TITLEID "010ff000ffff0117")
set(PACKAGE_NAME "app.switify")
set(PROJECT_ICON ${CMAKE_CURRENT_SOURCE_DIR}/resources/icon/icon.jpg)
set(PROJECT_RESOURCES ${CMAKE_CURRENT_SOURCE_DIR}/resources)

# --- cspot (same configuration the POC validated on hardware)
set(CSPOT_USE_PREGEN_PROTO ON  CACHE BOOL "" FORCE)
set(BELL_DISABLE_SINKS     ON  CACHE BOOL "" FORCE)
set(BELL_DISABLE_WEBSERVER ON  CACHE BOOL "" FORCE)
set(BELL_DISABLE_MQTT      ON  CACHE BOOL "" FORCE)
set(BELL_CODEC_VORBIS      ON  CACHE BOOL "" FORCE)
# Switify explicitly requests Spotify's OGG Vorbis streams. Keeping unrelated
# decoders resident only increases the NRO image and working set.
set(BELL_CODEC_AAC         OFF CACHE BOOL "" FORCE)
set(BELL_CODEC_MP3         OFF CACHE BOOL "" FORCE)
set(BELL_CODEC_ALAC        OFF CACHE BOOL "" FORCE)
set(BELL_CODEC_OPUS        OFF CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../vendor/cspot ${CMAKE_BINARY_DIR}/cspot)

# --- borealis
add_subdirectory(${BOREALIS_LIBRARY} ${CMAKE_BINARY_DIR}/borealis)

# --- app sources (plus the engine pieces shared with the POC target)
file(GLOB MAIN_SRC ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
list(APPEND MAIN_SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/../targets/switch/NXPlayer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../targets/switch/NXConsoleLog.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../targets/switch/ZeroconfHttpServer.cpp
)
if (PLATFORM_SWITCH)
    list(APPEND MAIN_SRC
        ${BOREALIS_LIBRARY}/lib/platforms/switch/switch_wrapper.c
        ${CMAKE_CURRENT_SOURCE_DIR}/../targets/switch/NXAudioSink.cpp
    )
endif ()

add_executable(${PROJECT_NAME} "${MAIN_SRC}")
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 20)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../targets/switch
)
target_compile_options(${PROJECT_NAME} PRIVATE -ffunction-sections -fdata-sections)
target_compile_definitions(Switify PRIVATE CURL_STATICLIB)
target_link_options(Switify PRIVATE "-Wl,-Map=${CMAKE_BINARY_DIR}/Switify.map")
target_link_libraries(Switify PRIVATE -Wl,--start-group cspot borealis curl z mbedtls mbedx509 mbedcrypto ouncevk-gl ounce m -Wl,--end-group)

