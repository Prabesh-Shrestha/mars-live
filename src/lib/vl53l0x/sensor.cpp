#include "sensor.h"

VL53L0XSensor::VL53L0XSensor()
    : _xshutPin(255),
      _hasXshutPin(false),
      _lastReadValid(false),
      _timeoutMs(200) {
}

VL53L0XSensor::VL53L0XSensor(uint8_t xshutPin)
    : _xshutPin(xshutPin),
      _hasXshutPin(true),
      _lastReadValid(false),
      _timeoutMs(200) {
}

bool VL53L0XSensor::begin(TwoWire* wire, bool setLongRange) {
    if (_hasXshutPin) {
        pinMode(_xshutPin, OUTPUT);
        digitalWrite(_xshutPin, HIGH);
        delay(10);
    }

    if (!_lox.begin(0x29, false, wire)) {
        _lastReadValid = false;
        return false;
    }

    applyBasicTuning(setLongRange);
    return true;
}

bool VL53L0XSensor::begin(uint8_t newAddress, TwoWire* wire, bool setLongRange) {
    if (_hasXshutPin) {
        pinMode(_xshutPin, OUTPUT);
        digitalWrite(_xshutPin, HIGH);
        delay(10);
    }

    if (!_lox.begin(newAddress, false, wire)) {
        _lastReadValid = false;
        return false;
    }

    applyBasicTuning(setLongRange);
    return true;
}

void VL53L0XSensor::applyBasicTuning(bool setLongRange) {
    // Timing budget can be adjusted later if needed.
    // This keeps startup simple and reliable.

    if (setLongRange) {
        // Conservative long-range mode settings.
        // These may reduce speed but improve usable distance.
        _lox.configSensor(Adafruit_VL53L0X::VL53L0X_SENSE_LONG_RANGE);
    } else {
        _lox.configSensor(Adafruit_VL53L0X::VL53L0X_SENSE_DEFAULT);
    }
}

bool VL53L0XSensor::readMillimeters(uint16_t& distanceMm) {
    _lox.rangingTest(&_measure, false);

    if (_measure.RangeStatus != 4) {
        distanceMm = _measure.RangeMilliMeter;
        _lastReadValid = true;
        return true;
    }

    distanceMm = 0;
    _lastReadValid = false;
    return false;
}

uint16_t VL53L0XSensor::readMillimeters() {
    uint16_t distance = 0;
    readMillimeters(distance);
    return distance;
}

bool VL53L0XSensor::isRangeValid() const {
    return _lastReadValid;
}

void VL53L0XSensor::setTimeout(uint16_t timeoutMs) {
    _timeoutMs = timeoutMs;
    (void)_timeoutMs;
    // Adafruit's wrapper does not expose a direct timeout setter
    // like some other VL53L0X libraries do.
}

void VL53L0XSensor::shutdown() {
    if (_hasXshutPin) {
        digitalWrite(_xshutPin, LOW);
    }
}

void VL53L0XSensor::powerOn() {
    if (_hasXshutPin) {
        digitalWrite(_xshutPin, HIGH);
        delay(10);
    }
}