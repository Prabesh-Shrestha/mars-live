#pragma once

#include <Arduino.h>

class Motor {
public:
    Motor(int rpwm, int lpwm, int ren, int len);

    void begin();
    void setSpeed(int speed);
    void stop();
    void brake();
    int getSpeed();

private:
    int _rpwm;
    int _lpwm;
    int _ren;
    int _len;

    int _speed;

    int clamp(int value);
};