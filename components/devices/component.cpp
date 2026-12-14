#include "component.h"

Component::Component() {

}

Component::~Component() {

}

void Component::set_name(std::string _name) {
    name = _name;
}

std::string &Component::get_name()  {
    return name;
}

void Component::set_channel(uint32_t _channel)  {
    channel = _channel;
}
uint32_t Component::get_channel()   {
    return channel;
}

void Component::set_type(uint32_t _type)    {
    type = _type;
}

uint32_t Component::get_type()  {
    return type;
}
