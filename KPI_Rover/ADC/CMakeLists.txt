set(KPI_Rover_ADC_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_ADC_Src
	${CMAKE_CURRENT_SOURCE_DIR}/ulAdc.c
	${CMAKE_CURRENT_SOURCE_DIR}/drvAdc.c
	${CMAKE_CURRENT_SOURCE_DIR}/hwADC.c
)

add_library(KPI_Rover_ADC STATIC)

target_include_directories(KPI_Rover_ADC PRIVATE
	${KPI_Rover_ADC_Inc}
)

target_sources(KPI_Rover_ADC PRIVATE
	${KPI_Rover_ADC_Src}
)

target_link_libraries(KPI_Rover_ADC PRIVATE
	FREERTOS_H
	HAL_H
	KPI_Rover_Database_H
	KPI_Rover_Logger_H
)

add_library(KPI_Rover_ADC_H INTERFACE)
target_include_directories(KPI_Rover_ADC_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
