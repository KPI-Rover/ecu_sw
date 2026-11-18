add_library(KPI_Rover STATIC
	KPIRover.c
)

target_include_directories(KPI_Rover PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}
)

set(KPIROVER_ARBITERS
	I2C
)

set(KPIROVER_COMPONENTS
	#Storage
	ADC
	Communication
	CAN_Test
	DIP
	Database
	Encoders
	ExternalI2C_Test
	IMU
	LEDMode
	Logger
	Motors
	PCA9685
	PCA9685_Test
	Servos
	Servos_Test
	Ultrasonic
	Ultrasonic_Test
)

foreach(arb ${KPIROVER_ARBITERS})
	add_subdirectory(Arbiters/${arb})
	target_link_libraries(KPI_Rover PRIVATE
		KPI_Rover_Arbiter_${arb}
		KPI_Rover_Arbiter_${arb}_H
	)
endforeach()

foreach(comp ${KPIROVER_COMPONENTS})
	add_subdirectory(${comp})
	target_link_libraries(KPI_Rover PRIVATE
		KPI_Rover_${comp}
		KPI_Rover_${comp}_H
	)
endforeach()

add_library(KPI_Rover_H INTERFACE)
target_include_directories(KPI_Rover_H INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)
