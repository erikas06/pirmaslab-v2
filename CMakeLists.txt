
cmake_minimum_required(VERSION 3.16)

project(pirmaslab VERSION 1.5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(programa
    main.cpp
    studentas.cpp
    zmogus.cpp
    failai.cpp
)

set(BENCHMARK_SOURCES
    benchmarks/studentas_comparison.cpp
    studentas.cpp
    zmogus.cpp
)

foreach(OPT_LEVEL IN ITEMS 1 2 3)
    set(BENCHMARK_TARGET "studentas_benchmark_O${OPT_LEVEL}")
    add_executable(${BENCHMARK_TARGET} ${BENCHMARK_SOURCES})
    target_include_directories(${BENCHMARK_TARGET} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
    )
    target_compile_definitions(${BENCHMARK_TARGET} PRIVATE
        STUDENTAS_BENCH_OPT_LEVEL=${OPT_LEVEL}
    )

    if(MSVC)
        if(OPT_LEVEL EQUAL 1)
            set(BENCHMARK_OPT_FLAG "/O1")
        elseif(OPT_LEVEL EQUAL 2)
            set(BENCHMARK_OPT_FLAG "/O2")
        else()
            set(BENCHMARK_OPT_FLAG "/Ox")
        endif()
        target_compile_options(${BENCHMARK_TARGET} PRIVATE ${BENCHMARK_OPT_FLAG})
        target_compile_options(${BENCHMARK_TARGET} PRIVATE /W4)
    else()
        set(BENCHMARK_OPT_FLAG "-O${OPT_LEVEL}")
        target_compile_options(${BENCHMARK_TARGET} PRIVATE ${BENCHMARK_OPT_FLAG})
        target_compile_options(${BENCHMARK_TARGET} PRIVATE -Wall -Wextra)
    endif()
endforeach()

include(CTest)
if(BUILD_TESTING)
    add_executable(studentas_tests
        tests/studentas_tests.cpp
        studentas.cpp
        zmogus.cpp
    )
    target_include_directories(studentas_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
    )
    if(MSVC)
        target_compile_options(studentas_tests PRIVATE /W4)
    else()
        target_compile_options(studentas_tests PRIVATE -Wall -Wextra)
    endif()
    add_test(NAME studentas_tests COMMAND studentas_tests)
endif()

if(MSVC)
    target_compile_options(programa PRIVATE /W4)
else()
    target_compile_options(programa PRIVATE -Wall -Wextra)
endif()
