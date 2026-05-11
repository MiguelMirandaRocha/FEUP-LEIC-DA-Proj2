cmake_minimum_required(VERSION 3.10)
project(RegisterAllocator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(PROJECT_SOURCES
    src/AllocationService.cpp
    src/Application.cpp
    src/CommandLineInterface.cpp
    src/InterferenceBuilder.cpp
    src/OutputWriter.cpp
    src/StringUtils.cpp
    src/WebBuilder.cpp
    src/coloring/BasicGraphColoring.cpp
    src/coloring/FreeGraphColoring.cpp
    src/coloring/GraphColoringUtils.cpp
    src/coloring/SpillingGraphColoring.cpp
    src/coloring/SplittingGraphColoring.cpp
    src/parsing/LiveRangeParser.cpp
    src/parsing/RegistersParser.cpp
)

add_executable(myProg
    main.cpp
    ${PROJECT_SOURCES}
)
target_include_directories(myProg PRIVATE include)

if(EXISTS "${CMAKE_SOURCE_DIR}/test_parser.cpp")
    add_executable(test_parser
        test_parser.cpp
        ${PROJECT_SOURCES}
    )
    target_include_directories(test_parser PRIVATE include)
endif()
