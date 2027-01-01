#pragma once
#include "../../globals.hpp"

class Config;

struct NetworkStruct {
    private:
        char _ssid[NETWORKS][33] = { "", "", "" }; // SSID list
        char _pass[NETWORKS][33] = { "", "", "" }; // Password list
        uint8_t _type = 0; // Connection type: 0 = dynamic IP, 1 = static IP
        char _ip[16] = ""; // Static IP address
        char _mask[16] = ""; // Static Subnet mask
        char _gw[16] = ""; // Static default gateway
        char _dns1[16] = ""; // Static DNS1 address
        char _dns2[16] = ""; // Static DNS2 address
        friend class Config;

    public:
        const char* ssid(unsigned int num) const { if(num >= NETWORKS) return ""; return _ssid[num]; }
        const char* pass(unsigned int num) const { if(num >= NETWORKS) return ""; return _pass[num]; }
        const bool type() const { return _type; }
        const char* ip() const { return _ip; }
        const char* mask() const { return _mask; }
        const char* gw() const { return _gw; }
        const char* dns1() const { return _dns1; }
        const char* dns2() const { return _dns2; }
};