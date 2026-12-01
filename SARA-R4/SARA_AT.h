#include <stdint.h>
#include <string.h>
#include "driver/uart.h"
#include "esp_log.h"

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @defgroup SARA-R4 AT Commands
 * 
 * @brief Performs Basic AT commands
 * 
 * @{
 */

bool sendATcmd(const char * cmd, char* rx_buff, uint16_t buff_size);
bool ATcmd_checknetwork(char* rx_buff, uint16_t buff_size);

/** @} */ // This closes the group
#ifdef __cplusplus
}
#endif