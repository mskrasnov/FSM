add_executable(fsm-app
	main.cpp
    tablemodel.cpp
    datapage.cpp
    splitpage.cpp
    page.cpp
    page_cpu.cpp
    page_cpufreq.cpp
    page_drm.cpp
    page_firmware.cpp
    mainwindow.cpp
)

target_link_libraries(fsm-app PRIVATE
	Qt6::Widgets
	Qt6::Concurrent
	fsm
)
target_include_directories(fsm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../fsm-lib)
