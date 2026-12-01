#include "SARA_AT.h"


static const char *TAG = "SARA-AT";

bool sendATcmd(const char * cmd, char* rx_buff, uint16_t buff_size){
    // Send ATI\r\n (5 bytes)
    uart_write_bytes(CONFIG_SARA_UART_PORT_NUM, cmd, strlen(cmd));
    bool completed = false;
    uint8_t tries = 2;
    while((!completed) & (tries>0)){
        // Wait up to 500ms for a response
        int len = uart_read_bytes(CONFIG_SARA_UART_PORT_NUM, rx_buff, (buff_size - 1), pdMS_TO_TICKS(500));
        if (len > 0) {
            rx_buff[len] = '\0';
            ESP_LOGI(TAG, "Modem replied:\n%s", rx_buff);
            if (strstr(rx_buff, "OK") != NULL)
                completed = true;
        } else
            ESP_LOGW(TAG, "No response from modem...");
        tries--;
    }
    return completed;
}

bool sendATcmdThenWait(const char * cmd, char* rx_buff, uint16_t buff_size){
    // Send ATI\r\n (5 bytes)
    uart_write_bytes(CONFIG_SARA_UART_PORT_NUM, cmd, strlen(cmd));
    bool completed = false;
    uint16_t tottime_s = 0;
    while((!completed) & (tottime_s<180)){
        // Wait up to 500ms for a response
        int len = uart_read_bytes(CONFIG_SARA_UART_PORT_NUM, rx_buff, (buff_size - 1), pdMS_TO_TICKS(1000));
        if (len > 0) {
            rx_buff[len] = '\0';
            ESP_LOGI(TAG, "Modem replied:\n%s", rx_buff);
            if ((strstr(rx_buff, "OK") != NULL) || (strstr(rx_buff, "ERROR") != NULL))
                completed = true;
        } else
            ESP_LOGW(TAG, "No response from modem...");
        tottime_s++;
    }
    return completed;
}

/***
 * AT+COPS - For network detection
 * AT+CFUN - For functionality, 0 is standard, 4 is airplane mode, 1 is configure
 * AT+CEREG - Determines network connectivity/registration
 * */

bool ATcmd_checknetwork(char* rx_buff, uint16_t buff_size){
    const char * cmd1 = "AT+CFUN?\r\n";
    sendATcmd(cmd1,rx_buff,buff_size);
    //const char * cmd2 = "AT+COPS=0\r\n";
    //sendATcmdThenWait(cmd2,rx_buff,buff_size);
    const char * cmd3 = "AT+CEREG?\r\n";
    return sendATcmdThenWait(cmd3,rx_buff,buff_size);
}

/** 
 * - AT+COPS=0 means the modem will search all networks and connect to 1 that the SIM 
 *   connects to.
 * - AT+CPIN? — Checks SIM status (must return +CPIN: READY)
 * - AT+CGDCONT=1,"IP","<AERIS_APN>"
 * 
 **/

/** Steps to register a new network:
 * 1) Check Pin: AT+CPIN? — Checks SIM status (must return +CPIN: READY)
 * 2) AT+CFUN=0 - Puts the modem into minimum functionality 
 * 3) AT+CGDCONT=1,"IP", "iot.aer.net"
 * 4) AT+CFUN=15 — Reboots the module to save and apply the profile and APN changes
 **/



/** Steps to connect to a registered network:
 * 1) AT+COPS=0 — Sets automatic operator selection (allows the Aeris SIM to roam onto supported local carriers).
 * 2) AT+CSQ? — Checks signal strength (values between 10 and 31 indicate usable signal; 99 means no signal).
 * 3) AT+CEREG? — Checks LTE-M / NB-IoT network registration status:
 *    - +CEREG: 0,1 means registered home
 *    - +CEREG: 0,5 means registered roaming, which is normal for Aeris SIMs
 *    - +CEREG: 0,2 (still searching) 
 *    - +CEREG: 0,3 (registration denied)
 * 4) AT+CGACT=1,1 — Activates PDP Context 1.
 * 5) AT+CGPADDR=1 — Queries the assigned IP address to confirm an active data connection.
 * **/


bool connect2network(char* rx_buff, uint16_t buff_size){
    // Send ATI\r\n (5 bytes)
    uart_write_bytes(CONFIG_SARA_UART_PORT_NUM, "AT+COPS?", strlen(cmd));
    char *cops_ptr = NULL;
    bool command_received = false;
    bool command_responded = false;
    bool copsvalid = false;
    while((!command_received)&(!command_responded)){
        // Wait up to 500ms for a response
        int len = uart_read_bytes(CONFIG_SARA_UART_PORT_NUM, rx_buff, (buff_size - 1), pdMS_TO_TICKS(500));
        if (len > 0) {
            rx_buff[len] = '\0';
            ESP_LOGI(TAG, "Modem replied:\n%s", rx_buff);
            if (strstr(rx_buff, "OK") != NULL)
                command_received = true;
            if(cops_ptr = strstr(rx_buff,"+AT+COPS:") != NULL){
                command_responded = true;
                // Delimiters: comma and space (handles "10,20" and "10, 20")
                const char *delims = ", ";
                char *token = strtok(cops_ptr+strlen("+AT+COPS:"), delims);
                while (token != NULL) {
                    char *endptr;
                    errno = 0; // Reset error state before conversion

                    long val = strtol(token, &endptr, 10);

                    // Validate conversion:
                    // 1. endptr == token: no digits were found
                    // 2. *endptr != '\0': trailing non-numeric characters (e.g., "12abc")
                    // 3. errno == ERANGE: number is too large/small for a long
                    if (endptr == token || *endptr != '\0' || errno == ERANGE) {
                        printf("Invalid token: '%s'\n", token);
                    } else {
                        // Check the numeric value here
                        if (val < 0) {
                            printf("Value %ld is negative\n", val);
                        } else if (val != 0) {
                            printf("Value %ld means it's ready!\n", val);
                            copsvalid=true;
                        } else {
                            printf("Valid value: %ld\n", val);
                        }
                    }
                    // Get next token
                    token = strtok(NULL, delims);
                }
            }
        } else
            ESP_LOGW(TAG, "No response from modem...");
        tries--;
    }

    uart_write_bytes(CONFIG_SARA_UART_PORT_NUM, "AT+CSQ?", strlen(cmd));
    bool command_received = false;
    bool command_responded = false;
    while((!command_received)&(!command_responded)){
        // Wait up to 500ms for a response
        int len = uart_read_bytes(CONFIG_SARA_UART_PORT_NUM, rx_buff, (buff_size - 1), pdMS_TO_TICKS(500));
        if (len > 0) {
            rx_buff[len] = '\0';
            ESP_LOGI(TAG, "Modem replied:\n%s", rx_buff);
            if (strstr(rx_buff, "OK") != NULL)
                command_received = true;
            if(strstr(rx_buff,"+AT+CSQ:"))
                command_responded = true
        } else
            ESP_LOGW(TAG, "No response from modem...");
        tries--;
    }

    return command_received;
}

