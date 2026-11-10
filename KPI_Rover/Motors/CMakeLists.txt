set(KPI_Rover_Motors_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_Motors_Src
	${CMAKE_CURRENT_SOURCE_DIR}/drvMotors.c
	${CMAKE_CURRENT_SOURCE_DIR}/ulGD.c
	${CMAKE_CURRENT_SOURCE_DIR}/ulMotorsController.c
	${CMAKE_CURRENT_SOURCE_DIR}/ulPID.c
)

add_library(KPI_Rover_Motors STATIC)

target_include_directories(KPI_Rover_Motors PRIVATE
	${KPI_Rover_Motors_Inc}
)

target_sources(KPI_Rover_Motors PRIVATE
	${KPI_Rover_Motors_Src}
)

target_link_libraries(KPI_Rover_Motors PRIVATE
	FREERTOS_H
	HAL_H
	KPI_Rover_Database_H
	KPI_Rover_Logger_H
	KPI_Rover_Arbiter_I2C_H
	KPI_Rover_Arbiter_I2C
	KPI_Rover_PCA9685_H
	KPI_Rover_PCA9685
)

add_library(KPI_Rover_Motors_H INTERFACE)
target_include_directories(KPI_Rover_Motors_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
