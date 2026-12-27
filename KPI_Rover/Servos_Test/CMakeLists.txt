set(KPI_Rover_Servos_Test_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_Servos_Test_Src
	${CMAKE_CURRENT_SOURCE_DIR}/Servos_Test.c
)

add_library(KPI_Rover_Servos_Test STATIC)

target_include_directories(KPI_Rover_Servos_Test PRIVATE
	${KPI_Rover_Servos_Test_Inc}
)

target_sources(KPI_Rover_Servos_Test PRIVATE
	${KPI_Rover_Servos_Test_Src}
)

target_link_libraries(KPI_Rover_Servos_Test PRIVATE
	HAL_H
	KPI_Rover_Servos_H
	KPI_Rover_Servos
)

add_library(KPI_Rover_Servos_Test_H INTERFACE)
target_include_directories(KPI_Rover_Servos_Test_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
