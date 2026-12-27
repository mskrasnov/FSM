add_library(fsm STATIC
	utils.cpp
	cpu.cpp
	cpu_freq.cpp
	drm.cpp
	firmware.cpp
)

target_include_directories(fsm PUBLIC 
	${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(fsm PUBLIC
	Qt6::Core
	Qt6::Concurrent
)
