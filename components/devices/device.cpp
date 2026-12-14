#include "device.h"

Device::Device(std::string _name, uint32_t _channels, uint32_t _id) : name(_name), channels(_channels), id(_id) {
    components.reserve(channels);
}

Device::~Device() {
    for (auto c : components)   {
        if (c != nullptr)   delete c;
    }
    components.clear();
}

void Device::set_name(std::string _name)    {
    name = _name;
}

std::string &Device::get_name() {
    return name;
}
