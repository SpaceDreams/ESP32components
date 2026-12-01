#include "SARA_Power.h"

static const char *TAG = "Power SARA TEST";

void app_main(void)
{
    init_sara();
    deinit_sara();
}