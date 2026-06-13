cmake_minimum_required(VERSION 3.16)
project(untitled)
set(SFML_STATIC_LIBRARIES TRUE)
set(CMAKE_CXX_STANDARD 17)

include_directories(
        ${CMAKE_SOURCE_DIR}/libs/SFML
)
# Ścieżka do plików CMake od SFML
set(SFML_DIR "C:/SFML/SFML-2.5.1/lib/cmake/SFML")

# Szukamy paczki SFML z grafiką, oknami i systemem
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Dodajemy nasz plik .cpp
add_executable(untitled src/main.cpp
        include/functions.h)

# Dodajemy include + linkujemy biblioteki
target_include_directories(untitled PRIVATE "C:/SFML/SFML-2.5.1/include")
target_link_libraries(untitled sfml-graphics sfml-window sfml-system)