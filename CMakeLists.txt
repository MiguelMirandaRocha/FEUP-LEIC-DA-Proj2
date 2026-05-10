cmake_minimum_required(VERSION 3.10)
project(RegisterAllocator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(PROJECT_SOURCES
    src/Application.cpp
    src/BasicGraphColoring.cpp
    src/CommandLineInterface.cpp
    src/FreeGraphColoring.cpp
    src/GraphColoringUtils.cpp
    src/InterferenceBuilder.cpp
    src/LiveRangeParser.cpp
    src/OutputWriter.cpp
    src/RegistersParser.cpp
    src/SpillingGraphColoring.cpp
    src/SplittingGraphColoring.cpp
    src/StringUtils.cpp
    src/WebBuilder.cpp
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
