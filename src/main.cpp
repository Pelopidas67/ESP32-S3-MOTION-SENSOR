#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <Arduino.h>

constexpr uint8_t RGB_PIN = 38;
constexpr uint8_t MotionSensorP = 6;

boolean MotionDetected = false;

unsigned long curr_t = millis();
unsigned long last_trigg_t = 0;
const int blink_duration = 5000;

void MotionDetector() {
    MotionDetected = true;
    last_trigg_t = millis();
}

void setup() {
    pinMode(RGB_PIN, OUTPUT);
    pinMode(MotionSensorP, INPUT);

    attachInterrupt(digitalPinToInterrupt(MotionSensorP), MotionDetector, RISING);
}

void loop() {
    curr_t = millis();

    if ((curr_t - last_trigg_t) < blink_duration) {
        rgbLedWrite(RGB_PIN, 200, 200, 200);
    }
    else {
        rgbLedWrite(RGB_PIN, 0, 0, 0);
        MotionDetected = false;
    }

}