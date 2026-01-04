cmake_minimum_required(VERSION 3.15)

project(RegressionProject
	VERSION 1.0.0
	LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES	
	src/main.cpp
)

add_executable(regression_app ${SOURCES})

target_include_directories(regression_app PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
	target_compile_options(regression_app PRIVATE /W4 /WX)
else()
	target_compile_options(regression_app PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

