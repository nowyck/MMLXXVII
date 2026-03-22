cmake_minimum_required(VERSION 3.21)
project(MotionSyncStandalone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(MotionSyncStandalone
    src/main.cpp
    src/App.cpp
    src/App.h
    src/CaptureManager.cpp
    src/CaptureManager.h
    src/Config.cpp
    src/Config.h
    src/D3DHelpers.cpp
    src/D3DHelpers.h
    src/Renderer.cpp
    src/Renderer.h
    src/Timer.cpp
    src/Timer.h
    src/Win32Window.cpp
    src/Win32Window.h
)

target_include_directories(MotionSyncStandalone PRIVATE src)

target_compile_definitions(MotionSyncStandalone PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)

target_link_libraries(MotionSyncStandalone PRIVATE
    d3d11
    dxgi
    d3dcompiler
    shcore
    user32
    gdi32
)

if (MSVC)
    target_compile_options(MotionSyncStandalone PRIVATE /W4 /EHsc)
endif()

file(COPY shaders/MotionSync.hlsl DESTINATION ${CMAKE_BINARY_DIR}/shaders)
file(COPY config/config.ini DESTINATION ${CMAKE_BINARY_DIR}/config)
