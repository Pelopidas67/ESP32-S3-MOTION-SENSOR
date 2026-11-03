#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <Arduino.h>
#include <secrets.h>
//#include <network.example.h>

const char* ssid = "WIFI_SSID";
const char* wifi_password = "WIFI_PASSWORD";

WiFiClientSecure client;
UniversalTelegramBot bot(TBOTtoken, client);

constexpr uint8_t RGB_PIN = 38;
constexpr uint8_t MotionSensorP = 6;

boolean MotionDetected = false;

unsigned long curr_t = millis();
unsigned long last_trigg_t = 0;
const int blink_duration = 5000;
int i = 0;

void MotionDetector() {
    MotionDetected = true;
    last_trigg_t = millis();
}

void setup() {
    Serial.begin(115200);

    pinMode(RGB_PIN, OUTPUT);
    pinMode(MotionSensorP, INPUT);

    attachInterrupt(digitalPinToInterrupt(MotionSensorP), MotionDetector, RISING);

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(5000);
        Serial.println("Connecting to network...");
    }

    bot.sendMessage(CHATBOT_ID, "Bot is pumped up!");
}


void loop() {
    curr_t = millis();
    
    if (MotionDetected == true) 
        if ((curr_t - last_trigg_t) < blink_duration && i == 0) {
            bot.sendMessage(CHATBOT_ID, "MOTION DETECTED");
            rgbLedWrite(RGB_PIN, 200, 200, 200);
            i++;
        }
        else if ((curr_t - last_trigg_t) < blink_duration && i > 0) {
            rgbLedWrite(RGB_PIN, 200, 200, 200);
        }

        else {
            rgbLedWrite(RGB_PIN, 0, 0, 0);
            MotionDetected = false;
            i = 0;
        }
}