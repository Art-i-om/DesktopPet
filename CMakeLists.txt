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

add_executable(DesktopPet src/main.cpp)

target_link_libraries(DesktopPet PRIVATE glkit)
