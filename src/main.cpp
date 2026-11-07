#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
//#include <secrets.h>
#include <secrets.example.h>

//=== WIFI INFO ===//
const char* ssid = "WIFI_SSID";
const char* wifi_password = "WIFI_PASSWORD";

//=== TELEGRAM BOT AND WIFI CLIENT ===/
WiFiClientSecure client;
UniversalTelegramBot bot(TBOTtoken, client);

//=== PINS ===//
constexpr uint8_t RGB_PIN = 38;
constexpr uint8_t MotionSensorP = 6;


//=== TIME TRACKING VARIABLES ===//
unsigned long curr_t = millis();
volatile unsigned long last_trigg_t = 0;
const int blink_duration = 5000;

TaskHandle_t TBOT_handle = nullptr;

//=== interrupt function ===//
void IRAM_ATTR MotionDetector() {
    last_trigg_t = millis();
    BaseType_t motion_flag = pdFALSE;
    vTaskNotifyGiveFromISR(TBOT_handle, &motion_flag);
    portYIELD_FROM_ISR(motion_flag);
}

void telegramTask(void* param) {
    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        bot.sendMessage(CHATBOT_ID, "Motion Detected!", "");
    }
}


void setup() {
    Serial.begin(115200);
    delay(2000);

    pinMode(RGB_PIN, OUTPUT);
    pinMode(MotionSensorP, INPUT);


    // === Connect to native WiFi router === //
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(50);
        Serial.println("Connecting to network...");
    }
    Serial.println("\nWiFi connected!");
    
    xTaskCreatePinnedToCore(telegramTask, "telegram", 12288, nullptr, 1, &TBOT_handle, 0);
    attachInterrupt(digitalPinToInterrupt(MotionSensorP), MotionDetector, RISING);


    client.setCACert(TELEGRAM_CERTIFICATE_ROOT);
    bot.sendMessage(CHATBOT_ID, "Bot is pumped up!");
}


void loop() {
    curr_t = millis();
    
    if ((curr_t - last_trigg_t) < blink_duration) {
        rgbLedWrite(RGB_PIN, 200, 200, 200);
    }
    else {
        rgbLedWrite(RGB_PIN, 0, 0, 0);
    }

}