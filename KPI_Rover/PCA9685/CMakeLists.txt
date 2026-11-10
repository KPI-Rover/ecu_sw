set(KPI_Rover_PCA9685_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_PCA9685_Src
	${CMAKE_CURRENT_SOURCE_DIR}/PCA9685.c
)

add_library(KPI_Rover_PCA9685 STATIC)

target_include_directories(KPI_Rover_PCA9685 PRIVATE
	${KPI_Rover_PCA9685_Inc}
)

target_sources(KPI_Rover_PCA9685 PRIVATE
	${KPI_Rover_PCA9685_Src}
)

target_link_libraries(KPI_Rover_PCA9685 PRIVATE
	HAL_H
	KPI_Rover_Arbiter_I2C_H
	KPI_Rover_Arbiter_I2C
)

add_library(KPI_Rover_PCA9685_H INTERFACE)
target_include_directories(KPI_Rover_PCA9685_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
