cmake_minimum_required(VERSION 3.2)
project(shadow)
set(CMAKE_CXX_STANDARD 17)

# 设置为Release模式以获得最佳性能
set(CMAKE_BUILD_TYPE Release)

if(CMAKE_COMPILER_IS_GNUCXX)
    # 最高优化级别，启用所有优化
    # set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -mtune=native -flto")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
    # 调试版本（已注释）
    # set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g")
endif(CMAKE_COMPILER_IS_GNUCXX)

option(VERBOSE "Allow VERBOSE or Phi Function" OFF)
# option(VERBOSE "Allow VERBOSE or Phi Function" ON)
if(VERBOSE)
	add_definitions("-DVERBOSE")
	message(STATUS "Allow VERBOSE or Phi Function")
else()
	message(STATUS "Not Allow VERBOSE or Phi Function")
endif()

add_executable(shadow main.cpp
        utils.h
        utils.cpp)
