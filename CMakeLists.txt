cmake_minimum_required(VERSION 3.28)  # Versi CMake yang mendukung C++23
project(ruen LANGUAGES CXX)

# Aktifkan C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<CONFIG:Debug>,EditAndContinue,ProgramDatabase>")

set(CMAKE_CXX_FLAGS_RELEASE "/O1 /GL /Gy /Zi")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/DEBUG /OPT:REF /OPT:ICF /LTCG")

# Tambahkan executable
add_executable(ruen WIN32 
    main.cpp

    core/win.cpp
    core/icons.cpp
    core/FontCache.cpp
    core/ImageCache.cpp

    renderer/renderer.cpp

    element/icon/icon.cpp
    element/text/text.cpp
    element/flow/flow.cpp 
    element/flex/flex.cpp
    element/image/image.cpp
    element/radio/radio.cpp
    element/slider/slider.cpp
    element/button/button.cpp
    element/input/input.cpp
    element/surface/surface.cpp
    element/placeholder/placeholder.cpp
    element/padding/padding.cpp
    element/checkbox/checkbox.cpp
    element/progressbar/progressbar.cpp
)


target_compile_definitions(ruen PRIVATE UNICODE _UNICODE)