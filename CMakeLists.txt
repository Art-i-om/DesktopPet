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

)

target_link_libraries(DesktopPet PRIVATE glkit)
target_compile_definitions(DesktopPet PRIVATE GLFW_INCLUDE_NONE)