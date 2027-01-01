cmake_minimum_required(VERSION 4.2)
project(DesktopPet LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        glkit
        GIT_REPOSITORY https://github.com/Art-i-om/GLKit.git
        GIT_TAG main
)
FetchContent_MakeAvailable(glkit)

FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(nlohmann_json)

set(BUILD_CURL_EXE OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

set(CURL_USE_SCHANNEL ON CACHE BOOL "" FORCE)
set(CURL_USE_OPENSSL OFF CACHE BOOL "" FORCE)

set(CURL_USE_LIBPSL OFF CACHE BOOL "" FORCE)
set(CURL_USE_LIBIDN2 OFF CACHE BOOL "" FORCE)
set(CURL_ZLIB OFF CACHE STRING "" FORCE)
set(CURL_BROTLI OFF CACHE STRING "" FORCE)
set(CURL_ZSTD OFF CACHE STRING "" FORCE)
set(USE_NGHTTP2 OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        curl
        GIT_REPOSITORY https://github.com/curl/curl.git
        GIT_TAG curl-8_17_0
)
FetchContent_MakeAvailable(curl)

add_executable(DesktopPet
        src/main.cpp
        src/core/Application.cpp
        src/pet/Pet.cpp
        src/pet/Pet.h
        src/graphics/Renderer.cpp
        src/graphics/Renderer.h
        src/input/Input.cpp
        src/input/Input.h
        src/math/Raycast.cpp
        src/math/Raycast.h
        src/core/Window.cpp
        src/core/Window.h
        src/pet/PetState.h
        src/pet/BehaviourSystem.cpp
        src/pet/BehaviourSystem.h
        src/core/Config.h
        src/ai/OpenAIClient.cpp
        src/ai/OpenAIClient.h

)

target_link_libraries(DesktopPet PRIVATE
        glkit
        CURL::libcurl
        nlohmann_json::nlohmann_json)

target_compile_definitions(DesktopPet PRIVATE GLFW_INCLUDE_NONE)