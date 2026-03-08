#include "lib/BTS7960/motor.h"
#include "lib/vl53l0x/sensor.h"

Motor motor(5, 6, 7, 8);
VL53L0XSensor tof;

uint16_t distanceMm = 0;

void setup() {
    Serial.begin(115200);
    Wire.begin();

    if (!tof.begin(&Wire, false)) {
        Serial.println("VL53L0X init failed");
        while (1) { delay(10); }
    }

    Serial.println("VL53L0X ready");

    motor.begin();
}

void loop() {
    if (tof.readMillimeters(distanceMm)) {
        Serial.print("Distance: ");
        Serial.print(distanceMm);
        Serial.println(" mm");
    } else {
        Serial.println("Out of range / invalid reading");
    }

    motor.setSpeed(200);
    delay(2000);

    motor.setSpeed(-200);
    delay(2000);

    motor.stop();
    delay(2000);
}