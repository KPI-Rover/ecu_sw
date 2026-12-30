set(KPI_Rover_Servos_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_Servos_Src
	${CMAKE_CURRENT_SOURCE_DIR}/hwServos.c
	${CMAKE_CURRENT_SOURCE_DIR}/drvServos.c
	${CMAKE_CURRENT_SOURCE_DIR}/ulServos.c
)

add_library(KPI_Rover_Servos STATIC)

target_include_directories(KPI_Rover_Servos PRIVATE
	${KPI_Rover_Servos_Inc}
)

target_sources(KPI_Rover_Servos PRIVATE
	${KPI_Rover_Servos_Src}
)

target_link_libraries(KPI_Rover_Servos PRIVATE
	HAL_H
	KPI_Rover_PCA9685_H
)

add_library(KPI_Rover_Servos_H INTERFACE)
target_include_directories(KPI_Rover_Servos_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
