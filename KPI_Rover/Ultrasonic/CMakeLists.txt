set(KPI_Rover_Ultrasonic_Inc
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPI_Rover_Ultrasonic_Src
	${CMAKE_CURRENT_SOURCE_DIR}/hwUltrasonic.c
	${CMAKE_CURRENT_SOURCE_DIR}/drvUltrasonic.c
)

add_library(KPI_Rover_Ultrasonic STATIC)

target_include_directories(KPI_Rover_Ultrasonic PRIVATE
	${KPI_Rover_Ultrasonic_Inc}
)

target_sources(KPI_Rover_Ultrasonic PRIVATE
	${KPI_Rover_Ultrasonic_Src}
)

target_link_libraries(KPI_Rover_Ultrasonic PRIVATE
	HAL_H
)

add_library(KPI_Rover_Ultrasonic_H INTERFACE)
target_include_directories(KPI_Rover_Ultrasonic_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
