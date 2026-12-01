# SARA-R4 Library

The CRB Camera Board utilizes the SARA-R422M8S modem for GPS and LTE mobile connection.

# Power Initialization/Deinitialization

This particular modem requires a specific power on and power off strategy. 

## Power On
1) For this board, power to the modem must be enabled
1) For this modem see section 4.2.8 [here](https://cdn.sparkfun.com/assets/3/4/4/5/c/SARA-R4_DataSheet.pdf); 
   which states the Power on pin must be toggled to 0V for 1 second then left floating to allow the modem to set it.
1) Finally the "AT" command can be sent over UART and an "OK" response should appear.

## Power Off
1) Writing to non-volitale flash creates two cases to power off:
   - If nothing was saved to the modem's non-volitale memory then flipping it off is fine. 
   - If something was saved then the modem must first be told with the command: "AT+CPWROFF"
1) For this board 

# Network Initialization
When the modem initially powers on and connects to a network it saves the connected network to it's internal memory to speed up
turning on next time. 
1) Verify Sim card is unlocked with "AT+CPIN?" This should respond with "+CPIN: READY"
1) Verify the Network can be found automatically with "AT+COPS?" if automatic it will respond: "+COPS: 0"
  - if the COPS is not 0 then it can be set with "AT+COPS=0"
1) Now poll "AT+CEREG?" to check for network registration:
  - it is still searching when it responds "+CEREG: 0,2"
  - it is successfull when it responds "+CEREG: 0,1" or "+CEREG: 0,5" where 5 is roaming
  - otherwise it was a failure
  - if registration takes to long the signal strength can be checked with "AT+CSQ"
