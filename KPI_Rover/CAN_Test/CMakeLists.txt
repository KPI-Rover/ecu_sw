set(KPI_Rover_CAN_Test_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_CAN_Test_Src
	${CMAKE_CURRENT_SOURCE_DIR}/hwCAN.c
	${CMAKE_CURRENT_SOURCE_DIR}/drvCAN.c
	${CMAKE_CURRENT_SOURCE_DIR}/CAN_Test.c
)

add_library(KPI_Rover_CAN_Test STATIC)

target_include_directories(KPI_Rover_CAN_Test PRIVATE
	${KPI_Rover_CAN_Test_Inc}
)

target_sources(KPI_Rover_CAN_Test PRIVATE
	${KPI_Rover_CAN_Test_Src}
)

target_link_libraries(KPI_Rover_CAN_Test PRIVATE
	HAL_H
	FREERTOS_H
)

add_library(KPI_Rover_CAN_Test_H INTERFACE)
target_include_directories(KPI_Rover_CAN_Test_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
