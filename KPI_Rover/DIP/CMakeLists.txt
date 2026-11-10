set(KPI_Rover_DIP_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_DIP_Src
	${CMAKE_CURRENT_SOURCE_DIR}/hwDIP.c
	${CMAKE_CURRENT_SOURCE_DIR}/drvDip.c
	${CMAKE_CURRENT_SOURCE_DIR}/ulDip.c
)

add_library(KPI_Rover_DIP STATIC)

target_include_directories(KPI_Rover_DIP PRIVATE
	${KPI_Rover_DIP_Inc}
)

target_sources(KPI_Rover_DIP PRIVATE
	${KPI_Rover_DIP_Src}
)

target_link_libraries(KPI_Rover_DIP PRIVATE
	FREERTOS_H
	HAL_H
)

add_library(KPI_Rover_DIP_H INTERFACE)
target_include_directories(KPI_Rover_DIP_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
