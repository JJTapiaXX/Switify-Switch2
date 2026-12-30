cmake_minimum_required(VERSION 3.13)

project(switify-background C CXX)

option(SWITIFY_LIGHTWEIGHT_OVERLAY
       "Build the reduced-resource overlay background service" OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT NINTENDO_SWITCH)
  message(FATAL_ERROR "Use the devkitPro Nintendo Switch toolchain")
endif()

add_compile_definitions(__SWITCH__ BELL_SWITCH_BOUNDED_STACKS)
add_compile_options(
  -mcpu=cortex-a78c+crypto
  -mtp=soft
  -ftls-model=local-exec
  -ffunction-sections
  -fdata-sections
)
add_link_options(-Wl,--gc-sections)

set(CSPOT_USE_PREGEN_PROTO ON CACHE BOOL "" FORCE)
set(BELL_DISABLE_SINKS ON CACHE BOOL "" FORCE)
set(BELL_DISABLE_WEBSERVER ON CACHE BOOL "" FORCE)
set(BELL_DISABLE_MQTT ON CACHE BOOL "" FORCE)
set(BELL_CODEC_VORBIS ON CACHE BOOL "" FORCE)
# SpotifyEngine explicitly requests OGG Vorbis 160/320 and cspot falls back
# to OGG Vorbis 96. AAC, MP3, ALAC, and Opus cannot be selected by either the
# artwork-enabled or artwork-free service, so carrying those decoders only
# increases the resident image.
set(BELL_CODEC_AAC OFF CACHE BOOL "" FORCE)
set(BELL_CODEC_MP3 OFF CACHE BOOL "" FORCE)
set(BELL_CODEC_ALAC OFF CACHE BOOL "" FORCE)
set(BELL_CODEC_OPUS OFF CACHE BOOL "" FORCE)
add_subdirectory(../../vendor/cspot ${CMAKE_CURRENT_BINARY_DIR}/cspot)

add_executable(switify-background
  engine/main.cpp
  engine/background_backend.cpp
  ../../switch2/libkaihen/source/plugin_server.cpp
  ../../switch2/libkaihen/source/plugin_runtime.cpp
  source/switify_service.cpp
  ../common/source/service_core.cpp
  ../../app/src/spotify_engine.cpp
  ../../app/src/app_settings.cpp
  ../../app/src/websocket_client.cpp
  ../../targets/switch/NXAudioSink.cpp
  ../../targets/switch/NXConsoleLog.cpp
  ../../targets/switch/NXPlayer.cpp
  ../../targets/switch/ZeroconfHttpServer.cpp
)

target_include_directories(switify-background PRIVATE
  engine
  source
  ../common/include
  ../../app/src
  ../../targets/switch
)


target_compile_definitions(switify-background PRIVATE CURL_STATICLIB SWITIFY_BACKGROUND_SERVICE)
target_link_libraries(switify-background PRIVATE -Wl,--start-group cspot curl z mbedtls mbedx509 mbedcrypto ounce_core m -Wl,--end-group)
