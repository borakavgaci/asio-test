cmake_minimum_required(VERSION 3.16)

project(asio-test LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ===== RAYLIB =====
set(RAYLIB_ROOT "C:/raylib")

add_library(raylib STATIC IMPORTED)
set_target_properties(raylib PROPERTIES
    IMPORTED_LOCATION             "${RAYLIB_ROOT}/lib/libraylib.a"
    INTERFACE_INCLUDE_DIRECTORIES "${RAYLIB_ROOT}/include"
)

if (WIN32)
    set(RAYLIB_SYSTEM_LIBS opengl32 gdi32 winmm)
endif()

# ===== ASIO =====
add_library(asio INTERFACE)
target_include_directories(asio INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/external/asio/include
)
target_compile_definitions(asio INTERFACE ASIO_STANDALONE)

# ===== EXECUTABLE'LAR =====
add_executable(server src/server.cpp)
target_link_libraries(server PRIVATE asio)

add_executable(client src/client.cpp)
target_link_libraries(client PRIVATE asio)

add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE
    asio
    raylib
    ${RAYLIB_SYSTEM_LIBS}
)

# Windows + MinGW için winsock
if (WIN32 AND MINGW)
    target_link_libraries(server PRIVATE ws2_32)
    target_link_libraries(client PRIVATE ws2_32)
    target_link_libraries(main   PRIVATE ws2_32)
endif()
