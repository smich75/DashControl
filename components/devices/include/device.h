#ifndef DEVICE_H
#define DEVICE_H

#pragma once

#include <component.h>
#include <string>
#include <vector>
#include <esp_netif_ip_addr.h>

class Device {
public:
    Device(std::string _name = "", uint32_t _channels = 0, uint32_t _id = 0);
    ~Device();

    void set_name(std::string _name);
    std::string &get_name();

private:
    std::string             name;
    uint32_t                channels;
    uint32_t                id;
    std::vector<Component *> components;
    esp_ip_addr_t           ip;
};

#endif