add_executable(fsm-app
	main.cpp
	mainwindow.cpp
	dataview.cpp
)

target_link_libraries(fsm-app PRIVATE
	Qt6::Widgets
	Qt6::Concurrent
	fsm
)
target_include_directories(fsm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../fsm-lib)
