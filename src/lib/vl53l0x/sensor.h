#pragma once

#include <Arduino.h>
#include <Adafruit_VL53L0X.h>

class VL53L0XSensor {
public:
    VL53L0XSensor();
    VL53L0XSensor(uint8_t xshutPin);

    bool begin(TwoWire* wire = &Wire, bool setLongRange = false);
    bool begin(uint8_t newAddress, TwoWire* wire = &Wire, bool setLongRange = false);

    bool readMillimeters(uint16_t& distanceMm);
    uint16_t readMillimeters();
    bool isRangeValid() const;

    void setTimeout(uint16_t timeoutMs);
    void shutdown();
    void powerOn();

private:
    Adafruit_VL53L0X _lox;
    VL53L0X_RangingMeasurementData_t _measure;

    uint8_t _xshutPin;
    bool _hasXshutPin;
    bool _lastReadValid;
    uint16_t _timeoutMs;

    void applyBasicTuning(bool setLongRange);
};