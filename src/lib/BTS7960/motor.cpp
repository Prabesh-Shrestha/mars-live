
#include "motor.h"

Motor::Motor(int rpwm, int lpwm, int ren, int len) {
    _rpwm = rpwm;
    _lpwm = lpwm;
    _ren = ren;
    _len = len;
    _speed = 0;
}

void Motor::begin() {
    pinMode(_rpwm, OUTPUT);
    pinMode(_lpwm, OUTPUT);
    pinMode(_ren, OUTPUT);
    pinMode(_len, OUTPUT);

    // Enable the driver
    digitalWrite(_ren, HIGH);
    digitalWrite(_len, HIGH);

    // Set PWM frequency for both PWM pins
    analogWriteFrequency(_rpwm, 20000);
    analogWriteFrequency(_lpwm, 20000);

    stop();
}