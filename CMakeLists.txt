
cmake_minimum_required(VERSION 3.16)

project(pirmaslab VERSION 3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(STUDENTAS_AS_STRUCT "Kompiliuoti Studentas kaip struct" OFF)

if(STUDENTAS_AS_STRUCT)
    add_compile_definitions(STUDENTAS_AS_STRUCT)
endif()

add_library(studentas
    studentas.cpp
    zmogus.cpp
)

target_include_directories(studentas PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(failai failai.cpp)
target_link_libraries(failai PUBLIC studentas)

add_library(balai SHARED balai.cpp)
target_compile_definitions(balai PRIVATE BALAI_DLL_BUILD)
set_target_properties(balai PROPERTIES PREFIX "" OUTPUT_NAME "balai")

add_executable(programa
    main.cpp
)

if(WIN32)
    enable_language(RC)
    target_sources(programa PRIVATE installer/programa.rc)
endif()

target_link_libraries(programa PRIVATE failai balai)

if(MINGW)
    target_link_options(programa PRIVATE -static -static-libgcc -static-libstdc++)
    target_link_options(balai PRIVATE -static -static-libgcc -static-libstdc++)
endif()

install(TARGETS programa RUNTIME DESTINATION .)

enable_testing()
add_executable(studentas_testai tests/studentas_testai.cpp)
target_link_libraries(studentas_testai PRIVATE failai)
add_test(NAME studentas_testai COMMAND studentas_testai)

if(MSVC)
    target_compile_options(programa PRIVATE /W4)
    target_compile_options(studentas PRIVATE /W4)
    target_compile_options(failai PRIVATE /W4)
    target_compile_options(balai PRIVATE /W4)
    target_compile_options(studentas_testai PRIVATE /W4)
else()
    target_compile_options(programa PRIVATE -Wall -Wextra)
    target_compile_options(studentas PRIVATE -Wall -Wextra)
    target_compile_options(failai PRIVATE -Wall -Wextra)
    target_compile_options(balai PRIVATE -Wall -Wextra)
    target_compile_options(studentas_testai PRIVATE -Wall -Wextra)
endif()
