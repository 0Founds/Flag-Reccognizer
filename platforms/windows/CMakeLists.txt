cmake_minimum_required(VERSION 3.10)
project(flag_recognizer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenCV REQUIRED)

add_executable(flag_recognizer
    src/main.cpp
    src/Screenshot.cpp
    src/FlagMatcher.cpp
)

target_include_directories(flag_recognizer PRIVATE ${OpenCV_INCLUDE_DIRS} src)
target_link_libraries(flag_recognizer PRIVATE ${OpenCV_LIBS})

if(WIN32)
    # gdi32 é precisa para a captura de ecrã nativa (BitBlt, GetDIBits, etc.)
    target_link_libraries(flag_recognizer PRIVATE gdi32)
endif()

# Copia a pasta data/ (bandeiras + nomes) para junto do executável,
# para poderes correr "./flag_recognizer" diretamente de dentro de build/.
add_custom_command(TARGET flag_recognizer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/../../data
            $<TARGET_FILE_DIR:flag_recognizer>/data
)
