#include "SARA_Power.h"
#include "SARA_AT.h"

static const char *TAG = "SARA-UART";

char rx_buf[UART_BUF_SIZE];
void init_sara_uart(){
    /* Configure parameters of an UART driver,
     * communication pins and install the driver */
    uart_config_t uart_config = {
        .baud_rate = SARA_UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    int intr_alloc_flags = 0;

#if CONFIG_UART_ISR_IN_IRAM
    intr_alloc_flags = ESP_INTR_FLAG_IRAM;
#endif

    ESP_ERROR_CHECK(uart_driver_install(SARA_UART_PORT_NUM, UART_BUF_SIZE * 2, 0, 0, NULL, intr_alloc_flags));
    ESP_ERROR_CHECK(uart_param_config(SARA_UART_PORT_NUM, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(SARA_UART_PORT_NUM, SARA_UART_TXD, SARA_UART_RXD, SARA_UART_RTS, SARA_UART_CTS));
}

void power_sara_on(){
    /**
    * \brief This function Powers on the SARA-R4 Modem at returns when a valid status response is received.
    */
    /**
     * **Step 1. Enable VCC**
     * - For the CRB cam board this means setting the inverted pin low.
     * - To prevent brownout provide a long enough delay for the modem to turn on
     */
    /// **Step 1. Enable VCC**
    /// For the CRB cam board this means setting the inverted pin low.
    // 1. Reset the pin to its default state
    gpio_reset_pin(SARA_VCC_PIN);

    // 2. Set the pin direction to output mode
    gpio_set_direction(SARA_VCC_PIN, GPIO_MODE_OUTPUT);

    // 3. Set the pin level to LOW (0)
    gpio_set_level(SARA_VCC_PIN, 0);

    vTaskDelay(pdMS_TO_TICKS(5000)); // To Prevent Brownout delay for 5 seconds
    /**
     * **Step 2. Enable PWR_ON Pin**
     * - This is pulled low for a minimum of 150ms to a maximum of 3200ms 
     *   (see section 4.2.8 [here](https://cdn.sparkfun.com/assets/3/4/4/5/c/SARA-R4_DataSheet.pdf)).
     * - 1000ms is chosen only because ubxlib has that number too.
     */
    // 1. Reset the pin to its default state
    gpio_reset_pin(SARA_PWR_ON_PIN);

    // 2. Set the pin direction to output mode
    gpio_set_direction(SARA_PWR_ON_PIN, GPIO_MODE_OUTPUT);

    // 3. Set the pin level to LOW (0)
    gpio_set_level(SARA_PWR_ON_PIN, 0);
    vTaskDelay(pdMS_TO_TICKS(1000));
    /**
     * **Step 3. Disable PWR_ON Pin**
     * - This needs to be floating to allow the Modem to set the voltage 
     */
    // 1. Reset the pin to its default state
    gpio_reset_pin(SARA_PWR_ON_PIN);

    // 2. Set the pin direction to output mode
    gpio_set_direction(SARA_PWR_ON_PIN, GPIO_MODE_INPUT);
    gpio_set_pull_mode(SARA_PWR_ON_PIN, GPIO_FLOATING);
}

void init_sara(){
    const char *cmd = "AT\r\n";
    init_sara_uart();
    if(sendATcmd(cmd,rx_buf,UART_BUF_SIZE))
        ESP_LOGI(TAG, "SARA-R422M8S is ready to use");
    else{
        power_sara_on();
        ESP_LOGI(TAG, "Waiting for SARA-R422M8S to boot...");
        while(!sendATcmd(cmd,rx_buf,UART_BUF_SIZE));
    }
}

void deinit_sara()
{
    const char *off_cmd = "AT+CPWROFF\r\n";
    ESP_LOGI(TAG, "Sending graceful power-off command...");
    uart_flush_input(SARA_UART_PORT_NUM);
    uart_write_bytes(SARA_UART_PORT_NUM, off_cmd, strlen(off_cmd));

    // Poll UART for up to 30 seconds waiting for "OK"
    int elapsed_ms = 0;
    uint16_t wait_ms=60000;
    while (elapsed_ms < wait_ms) {
        int len = uart_read_bytes(SARA_UART_PORT_NUM, rx_buf, UART_BUF_SIZE - 1, pdMS_TO_TICKS(500));
        if (len > 0) {
            rx_buf[len] = '\0';
            if (strstr(rx_buf, "OK") != NULL) {
                ESP_LOGI(TAG, "Modem acknowledged power-off.");
                break;
            }
            else if (elapsed_ms>wait_ms-501)
                ESP_LOGE(TAG, "Modem never acknowledged power-off.");
        }
        elapsed_ms += 500;
    }

    // Wait 500ms for internal power rails (V_INT) to fully collapse
    vTaskDelay(pdMS_TO_TICKS(1000));
/*
    // Safe to cut VCC regulator power now (adjust level if your EN pin is active-HIGH)
    // 1. Reset the pin to its default state
    gpio_reset_pin(SARA_VCC_PIN);

    // 2. Set the pin direction to output mode
    gpio_set_direction(SARA_VCC_PIN, GPIO_MODE_INPUT);
    gpio_set_pull_mode(SARA_VCC_PIN, GPIO_FLOATING);
    ESP_LOGI(TAG, "VCC rail disabled.");
    ESP_ERROR_CHECK(uart_driver_delete(SARA_UART_PORT_NUM));
*/
    // Delete UART Driver:
    uart_driver_delete(CONFIG_SARA_UART_PORT_NUM);
}

bool checknetwork(){
    return ATcmd_checknetwork(rx_buf,UART_BUF_SIZE);
};