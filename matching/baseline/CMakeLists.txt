cmake_minimum_required(VERSION 3.2)
project(naive)
set(CMAKE_CXX_STANDARD 11)
if(CMAKE_COMPILER_IS_GNUCXX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
    # set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g")
endif(CMAKE_COMPILER_IS_GNUCXX)

option(VERBOSE "Allow Verbose or Phi Function" OFF)
# option(VERBOSE "Allow Verbose or Phi Function" ON)
if(VERBOSE)
	add_definitions("-DVERBOSE")
	message(STATUS "Allow Verbose or Phi Function")
else()
	message(STATUS "Not Allow Verbose or Phi Function")
endif()

add_executable(naive main.cpp
        dictionary.h
        utils.h
        utils.cpp)
