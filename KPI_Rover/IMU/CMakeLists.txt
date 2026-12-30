set(KPI_Rover_IMU_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_IMU_Src
	${CMAKE_CURRENT_SOURCE_DIR}/drvImu.c
	${CMAKE_CURRENT_SOURCE_DIR}/ulImu.c
)

add_library(KPI_Rover_IMU STATIC)

target_include_directories(KPI_Rover_IMU PRIVATE
	${KPI_Rover_IMU_Inc}
)

target_sources(KPI_Rover_IMU PRIVATE
	${KPI_Rover_IMU_Src}
)

target_link_libraries(KPI_Rover_IMU PRIVATE
	FREERTOS_H
	HAL_H
	KPI_Rover_Database_H
	KPI_Rover_Logger_H
	KPI_Rover_Arbiter_I2C_H
	KPI_Rover_Arbiter_I2C
)

add_library(KPI_Rover_IMU_H INTERFACE)
target_include_directories(KPI_Rover_IMU_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
