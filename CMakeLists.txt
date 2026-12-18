
cmake_minimum_required(VERSION 3.16)

project(pirmaslab VERSION 1.5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(STUDENTAS_AS_STRUCT "Kompiliuoti Studentas kaip struct" OFF)

if(STUDENTAS_AS_STRUCT)
    add_compile_definitions(STUDENTAS_AS_STRUCT)
endif()

add_executable(programa
    main.cpp
    studentas.cpp
    zmogus.cpp
    failai.cpp
)

if(MSVC)
    target_compile_options(programa PRIVATE /W4)
else()
    target_compile_options(programa PRIVATE -Wall -Wextra)
endif()
