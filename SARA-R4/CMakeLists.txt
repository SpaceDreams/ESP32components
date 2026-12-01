idf_component_register(SRCS "main.c" "SARA.c" "SARA_AT.c"
                    REQUIRES esp_driver_uart esp_driver_gpio esp_driver_usb_serial_jtag
                    INCLUDE_DIRS ".")
