set(KPI_Rover_Logger_Inc
	#${PROJECT_KPIROVER_DIR}
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_Logger_Src
	${CMAKE_CURRENT_SOURCE_DIR}/ulUlog.c
	${CMAKE_CURRENT_SOURCE_DIR}/ulog.c
)

add_library(KPI_Rover_Logger STATIC)

target_include_directories(KPI_Rover_Logger PRIVATE
	${KPI_Rover_Logger_Inc}
)

target_sources(KPI_Rover_Logger PRIVATE
	${KPI_Rover_Logger_Src}
)

target_link_libraries(KPI_Rover_Logger PRIVATE
	FREERTOS_H
	HAL_H
)

add_library(KPI_Rover_Logger_H INTERFACE)
target_include_directories(KPI_Rover_Logger_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
