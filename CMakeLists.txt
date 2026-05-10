cmake_minimum_required(VERSION 3.10)
project(RegisterAllocator)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(myProg
    main.cpp
    src/Application.cpp
    src/LiveRangeParser.cpp
    src/WebBuilder.cpp
    src/InterferenceBuilder.cpp
    src/RegistersParser.cpp
    src/CommandLineInterface.cpp
    src/BasicGraphColoring.cpp
    src/FreeGraphColoring.cpp
    src/GraphColoringUtils.cpp
    src/OutputWriter.cpp
    src/SpillingGraphColoring.cpp
    src/SplittingGraphColoring.cpp
    src/StringUtils.cpp
)
target_include_directories(myProg PRIVATE include)

if(EXISTS "${CMAKE_SOURCE_DIR}/test_parser.cpp")
    add_executable(test_parser
        test_parser.cpp
        src/LiveRangeParser.cpp
        src/RegistersParser.cpp
        src/WebBuilder.cpp
        src/InterferenceBuilder.cpp
        src/BasicGraphColoring.cpp
        src/FreeGraphColoring.cpp
        src/GraphColoringUtils.cpp
        src/OutputWriter.cpp
        src/SpillingGraphColoring.cpp
        src/SplittingGraphColoring.cpp
        src/StringUtils.cpp
    )
    target_include_directories(test_parser PRIVATE include)
endif()
