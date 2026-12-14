#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <dashboard.h>

extern "C" void app_main(void) {
    DashBoard::get()->start();
}
