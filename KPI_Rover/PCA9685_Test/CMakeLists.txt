set(KPI_Rover_PCA9685_Test_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_PCA9685_Test_Src
	${CMAKE_CURRENT_SOURCE_DIR}/PCA9685_Test.c
)

add_library(KPI_Rover_PCA9685_Test STATIC)

target_include_directories(KPI_Rover_PCA9685_Test PRIVATE
	${KPI_Rover_PCA9685_Test_Inc}
)

target_sources(KPI_Rover_PCA9685_Test PRIVATE
	${KPI_Rover_PCA9685_Test_Src}
)

target_link_libraries(KPI_Rover_PCA9685_Test PRIVATE
	HAL_H
	KPI_Rover_Arbiter_I2C_H
	KPI_Rover_Arbiter_I2C
	KPI_Rover_PCA9685_H
	KPI_Rover_PCA9685
)

add_library(KPI_Rover_PCA9685_Test_H INTERFACE)
target_include_directories(KPI_Rover_PCA9685_Test_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
