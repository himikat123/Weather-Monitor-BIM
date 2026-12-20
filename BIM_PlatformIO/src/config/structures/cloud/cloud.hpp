#pragma once

#include "./thingspeak.hpp"
#include "./narodmon.hpp"
#include "./mqtt.hpp"

class Config;

struct CloudStruct {
    public:
        ThinspeakReceiveStruct thingspeakReceive;
        ThingspeakSendStruct thingspeakSend;
        NarodmonSendStruct narodmonSend;
};