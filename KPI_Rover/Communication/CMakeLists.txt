set(KPI_Rover_Communication_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_Communication_Src
	${CMAKE_CURRENT_SOURCE_DIR}/hwUSART3.c
	${CMAKE_CURRENT_SOURCE_DIR}/crc16.c
	${CMAKE_CURRENT_SOURCE_DIR}/drvUart.c
	${CMAKE_CURRENT_SOURCE_DIR}/UARTTransport.c
	${CMAKE_CURRENT_SOURCE_DIR}/ProtocolHandler.c
)

add_library(KPI_Rover_Communication STATIC)

target_include_directories(KPI_Rover_Communication PRIVATE
	${KPI_Rover_Communication_Inc}
)

target_sources(KPI_Rover_Communication PRIVATE
	${KPI_Rover_Communication_Src}
)

target_link_libraries(KPI_Rover_Communication PRIVATE
	FREERTOS_H
	HAL_H
	KPI_Rover_Database_H
)

add_library(KPI_Rover_Communication_H INTERFACE)
target_include_directories(KPI_Rover_Communication_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
