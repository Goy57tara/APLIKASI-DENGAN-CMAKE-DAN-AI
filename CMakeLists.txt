cmake_minimum_required(VERSION 3.10.0)
project(KALKULATOR VERSION 1.0.0 LANGUAGES C CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files
add_executable(KALKULATOR 
    main.cpp
    src/calculator.cpp
)

# Add include directories
target_include_directories(KALKULATOR PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Link Windows libraries
target_link_libraries(KALKULATOR user32 gdi32)

# Subsystem Windows (hides console)
if(MSVC)
    target_link_options(KALKULATOR PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
endif()

include(CTest)
enable_testing()

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
