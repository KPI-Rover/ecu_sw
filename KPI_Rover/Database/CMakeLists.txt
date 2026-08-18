set(KPI_Rover_Database_Inc
	#${PROJECT_KPIROVER_DIR}
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_Database_Src
	${CMAKE_CURRENT_SOURCE_DIR}/ulDatabase.c
)

add_library(KPI_Rover_Database STATIC)

target_include_directories(KPI_Rover_Database PRIVATE ${KPI_Rover_Database_Inc})
target_sources(KPI_Rover_Database PRIVATE ${KPI_Rover_Database_Src})
target_link_libraries(KPI_Rover_Database PRIVATE FREERTOS_H KPI_Rover_Logger_H)

add_library(KPI_Rover_Database_H INTERFACE)
target_include_directories(KPI_Rover_Database_H INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
