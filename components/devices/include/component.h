#ifndef COMPONENT_H
#define COMPONENT_H

#pragma once

#include <cstdint>
#include <string>

class Device;

class Component {
public:
    Component();
    ~Component();

    void set_name(std::string _name);
    std::string &get_name();

    void set_channel(uint32_t _channel);
    uint32_t get_channel();

    void set_type(uint32_t _type);
    uint32_t get_type();

private:
    Device *parent;
    uint32_t    channel;
    uint32_t    type;
    std::string name;
};

#endif