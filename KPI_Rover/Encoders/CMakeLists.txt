set(KPI_Rover_Encoders_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_Encoders_Src
	${CMAKE_CURRENT_SOURCE_DIR}/drvEncoder.c
	${CMAKE_CURRENT_SOURCE_DIR}/ulEncoder.c
	${CMAKE_CURRENT_SOURCE_DIR}/hwTIM.c
)

add_library(KPI_Rover_Encoders STATIC)

target_include_directories(KPI_Rover_Encoders PRIVATE
	${KPI_Rover_Encoders_Inc}
)

target_sources(KPI_Rover_Encoders PRIVATE
	${KPI_Rover_Encoders_Src}
)

target_link_libraries(KPI_Rover_Encoders PRIVATE
	FREERTOS_H
	HAL_H
	KPI_Rover_Database_H
	KPI_Rover_Logger_H
)

add_library(KPI_Rover_Encoders_H INTERFACE)
target_include_directories(KPI_Rover_Encoders_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
