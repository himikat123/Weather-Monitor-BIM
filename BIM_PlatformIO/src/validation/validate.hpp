#pragma once

class Validate {
    public:
        static Validate& getInstance() {
            static Validate instance;
            return instance;
        }

        Validate(const Validate&) = delete;
        void operator=(const Validate&) = delete;

        bool temp(float t);
        bool hum(float h);
        bool presHPA(float p);
        bool presMM(float p);
        bool presANY(float p);
        bool light(float l);
        bool windSpeed(int w);
        bool windDir(int w);
        bool volt(float v);
        bool batVolt(float v);
        bool batLvl(int l);
        bool batPercent(int p);
        bool thingVolt(float v);
        bool absoluteHum(float ah);
        bool dewPoint(float dp, float temp);

    private:
        Validate() {}
};

inline Validate& validate = Validate::getInstance();