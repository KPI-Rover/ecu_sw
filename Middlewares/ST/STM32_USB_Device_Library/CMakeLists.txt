add_library(STM32_USB_Device_Library OBJECT)

target_sources(STM32_USB_Device_Library PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/Class/CDC/Src/usbd_cdc.c
	${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/usbd_core.c
	${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/usbd_ctlreq.c
	${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/usbd_ioreq.c
	${CMAKE_CURRENT_SOURCE_DIR}/USB_DEVICE/App/usbd_cdc_if.c
	${CMAKE_CURRENT_SOURCE_DIR}/USB_DEVICE/App/usbd_desc.c
	${CMAKE_CURRENT_SOURCE_DIR}/USB_DEVICE/App/usb_device.c
	${CMAKE_CURRENT_SOURCE_DIR}/USB_DEVICE/Target/usbd_conf.c
)
target_include_directories(STM32_USB_Device_Library PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/Class/CDC/Inc
	${CMAKE_CURRENT_SOURCE_DIR}/Core/Inc
	${CMAKE_CURRENT_SOURCE_DIR}/USB_DEVICE/App
	${CMAKE_CURRENT_SOURCE_DIR}/USB_DEVICE/Target
)

target_link_libraries(STM32_USB_Device_Library PRIVATE
	HAL_H
	FREERTOS_H
)
