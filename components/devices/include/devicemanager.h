#ifndef DEVICEMANAGER_H
#define DEVICEMANAGER_H

#pragma once

#include <cstdint>
#include <device.h>

class DeviceManager {
public:
    DeviceManager();
    ~DeviceManager();

    Device *create_shelly_device(uint32_t type, char *name);

private:

};

#endif