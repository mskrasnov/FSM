cmake_minimum_required(VERSION 3.20)

project(FSM
	VERSION 0.10.0
	DESCRIPTION "FSM is a simple system monitor tool for GNU/Linux"
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS
	Core
	Widgets
	Concurrent
)

add_subdirectory(fsm-lib)
add_subdirectory(fsm-app)
