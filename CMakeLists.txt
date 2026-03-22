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
    src/Overlay.cpp
    src/Overlay.h
    src/Renderer.cpp
    src/Renderer.h
    src/Timer.cpp
    src/Timer.h
    src/Win32Window.cpp
    src/Win32Window.h
    resources/app.rc
)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
)

target_sources(MotionSyncStandalone PRIVATE ${IMGUI_SOURCES})

target_include_directories(MotionSyncStandalone PRIVATE src ${IMGUI_DIR} ${IMGUI_DIR}/backends)

target_compile_definitions(MotionSyncStandalone PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)

target_link_libraries(MotionSyncStandalone PRIVATE
    d3d11
    dxgi
    d3dcompiler
    shcore
    user32
    gdi32
    imm32
    windowsapp
)

if (MSVC)
    target_compile_options(MotionSyncStandalone PRIVATE /W4 /EHsc)
endif()

file(COPY shaders/MotionSync.hlsl DESTINATION ${CMAKE_BINARY_DIR}/shaders)
file(COPY config/config.ini DESTINATION ${CMAKE_BINARY_DIR}/config)
