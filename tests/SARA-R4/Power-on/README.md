# Intro:

The CRB Camera board uses a SARA-R422M8S. This test is simply to turn on the modem, send an AT command and then turn off.

# Details

To power on the SARA-R4 set GPIO1 to high.

On the SARA_R4 the UART pins 12 and 13 are connected to a MOSFET level shifter which then outputs to pins 36 and 37

1) pin 15 on the SARA-R4 is connected to IO3_LET-Start Pin 15 on the esp32s3
2) SARA-R4 Pin 12 TXD is level shifted then connected to Pin 37 on the ESP32 labeled TX-ESP32-S3/TXD0
2) SARA-R4 Pin 13 RXD is level shifted then connected to Pin 36 on the ESP32 labeled RX-ESP32-S3/RXD0
2) SARA-R4 Pin 47 TXD-GNSS is level shifted then connected to Pin 23 on the ESP32 labeled IO21_RX-GNSS/IO21

Pinout and datasheet is [here](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf):

1) pin 15 on the SARA-R4 is connected to IO3 -> GPIO3
1) pin 12 -> TXD0 -> GPIO43
1) pin 13 -> RXD0 -> GPIO44
1) pin 47 -> IO21 -> GPIO21



The SARA-R4 Internet Applications Development Guide is hosted by sparkfun [here](https://docs.sparkfun.com/SparkFun_MicroMod_LTE_GNSS_Function_Board_u-blox_SARA-R5/assets/component_documentation/Internet-applications-development-guide_AppNote_UBX-20032566.pdf).

The SARA-R4 AT commands guid is hosted by sparkfun [here](https://cdn.sparkfun.com/assets/8/6/3/1/e/SARA-R4_ATCommands_UBX-17003787.pdf)