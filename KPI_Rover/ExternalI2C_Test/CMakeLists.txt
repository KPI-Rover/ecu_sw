set(KPI_Rover_ExternalI2C_Test_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_ExternalI2C_Test_Src
	${CMAKE_CURRENT_SOURCE_DIR}/ExternalI2C_Test.c
)

add_library(KPI_Rover_ExternalI2C_Test STATIC)

target_include_directories(KPI_Rover_ExternalI2C_Test PRIVATE
	${KPI_Rover_ExternalI2C_Test_Inc}
)

target_sources(KPI_Rover_ExternalI2C_Test PRIVATE
	${KPI_Rover_ExternalI2C_Test_Src}
)

target_link_libraries(KPI_Rover_ExternalI2C_Test PRIVATE
	HAL_H
	FREERTOS_H
	KPI_Rover_Arbiter_I2C_H
)

add_library(KPI_Rover_ExternalI2C_Test_H INTERFACE)
target_include_directories(KPI_Rover_ExternalI2C_Test_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
