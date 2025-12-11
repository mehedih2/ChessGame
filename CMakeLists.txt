cmake_minimum_required(VERSION 3.10)
project(ChessGame)

set(CMAKE_CXX_STANDARD 17)

# ✅ Correct SFML path for your system
set(SFML_DIR "E:/mingw13/SFML-2.6.2/lib/cmake/SFML")

find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

include_directories(${SFML_INCLUDE_DIRS} include)

add_executable(chess src/main.cpp)

target_link_libraries(chess sfml-graphics sfml-window sfml-system)
