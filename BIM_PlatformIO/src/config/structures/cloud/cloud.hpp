#pragma once

#include "./thingspeak.hpp"
#include "./narodmon.hpp"

class Config;

struct CloudStruct {
    public:
        ThinspeakReceiveStruct thingspeakReceive;
        ThingspeakSendStruct thingspeakSend;
        NarodmonSendStruct narodmonSend;
};