#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"
// Power Configuration
#define SARA_VCC_PIN 1 //GPIO 1
#define SARA_PWR_ON_PIN 3 //GPIO 3


// UART Configuration
#define SARA_UART_TXD (CONFIG_SARA_UART_TXD)
#define SARA_UART_RXD (CONFIG_SARA_UART_RXD)
#define SARA_UART_RTS (UART_PIN_NO_CHANGE)
#define SARA_UART_CTS (UART_PIN_NO_CHANGE)

#define SARA_UART_PORT_NUM      (CONFIG_SARA_UART_PORT_NUM)
#define SARA_UART_BAUD_RATE     (CONFIG_SARA_UART_BAUD_RATE)
#define UART_BUF_SIZE (1024)

extern char rx_buf[UART_BUF_SIZE];

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @defgroup SARA-R4
 * 
 * @brief Performs Initialization and deinitialization tasks
 * 
 * @{
 */
void power_sara_on();
void init_sara();
void deinit_sara();
bool checknetwork();

/** @} */ // This closes the group
#ifdef __cplusplus
}
#endif