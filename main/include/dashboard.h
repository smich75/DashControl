#ifndef DASHBOARD_H
#define DASHBOARD_H

#pragma once

#include <device.h>
#include <freertos/FreeRTOS.h>
#include <lvgl.h>
#include <driver/i2c_master.h>
#include <vector>

#define MAX_DEVICES 256

class DashBoard {
public:
    static DashBoard *get();
    lv_display_t *get_display() { return display;   }
    virtual ~DashBoard() = default;
    void    start();
    
private:
    void hw_init();
    DashBoard();
    static DashBoard *ptr;
    TaskHandle_t    task_handle;
    lv_display_t    *display = nullptr;
    i2c_master_bus_handle_t i2c_bus_handle = nullptr;
    std::vector<Device *> devices;
};

#endif