#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

#include "nvs.h"
#include "nvs_flash.h"

#include <Adafruit_CAP1188.h>

const int BUTTON1_PIN = 13;
const int BUTTON2_PIN = 32;
const int BUTTON3_PIN = 33;

#define CAP1188_CLK   14
#define CAP1188_MISO  27
#define CAP1188_MOSI  26
#define CAP1188_CS    25
#define CAP1188_RESET -1

Adafruit_CAP1188 cap(
    CAP1188_CLK,
    CAP1188_MISO,
    CAP1188_MOSI,
    CAP1188_CS,
    CAP1188_RESET
);

bool capAvailable = false;


// AWS server 
const char AWS_IP[] = "3.16.1.142";
const int  AWS_PORT = 5000;


char ssid[50];
char pass[50];


void nvs_access() {
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
        err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    nvs_handle_t handle;
    err = nvs_open("storage", NVS_READWRITE, &handle);
    if (err != ESP_OK) {
        Serial.println("Failed to open NVS");
        return;
    }

    size_t ssid_len = sizeof(ssid);
    size_t pass_len = sizeof(pass);

    err = nvs_get_str(handle, "ssid", ssid, &ssid_len);
    err |= nvs_get_str(handle, "pass", pass, &pass_len);

    if (err != ESP_OK) {
        Serial.println("Failed to read WiFi credentials from NVS");
    }

    nvs_close(handle);
}

int getLowestTouchedPad(uint8_t touched) {
    for (int i = 0; i < 8; i++) {
        if (touched & (1 << i)) {
            return i + 1; 
        }
    }
    return -1; 
}


void sendGymRequest(const char* station, const char* request_type) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected, skipping request");
        return;
    }

    HTTPClient http;

    String url = String("http://") + AWS_IP + ":" + AWS_PORT + "/send_request";
    http.begin(url);
    http.addHeader("Content-Type", "application/json");

    String payload =
        String("{") +
        "\"station\":\"" + station + "\"," +
        "\"request_type\":\"" + request_type + "\"" +
        "}";

    Serial.println("Sending payload:");
    Serial.println(payload);

    int httpCode = http.POST(payload);

    if (httpCode > 0) {
        Serial.printf("HTTP %d\n", httpCode);
        Serial.println(http.getString());
    } else {
        Serial.printf("HTTP request failed: %s\n",
                      http.errorToString(httpCode).c_str());
    }

    http.end();
}

void setup() {
    Serial.begin(9600);
    delay(1000);

    pinMode(BUTTON1_PIN, INPUT_PULLUP);
    pinMode(BUTTON2_PIN, INPUT_PULLUP);
    pinMode(BUTTON3_PIN, INPUT_PULLUP);

    Serial.println("Initializing CAP1188 (SPI)...");
    if (!cap.begin()) {
        Serial.println("CAP1188 not found");
        while (1);
    }
    Serial.println("CAP1188 found!");
    capAvailable = true;

    Serial.println("Initializing NVS...");
    nvs_access();

    Serial.print("Connecting to WiFi: ");
    Serial.println(ssid);

    WiFi.begin(ssid, pass);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
}

void loop() {
    if (digitalRead(BUTTON1_PIN) == LOW) {
        Serial.println("Spotter Requested");
        const char REQUEST_TYPE[] = "Spotter Requested";


        uint8_t touched = cap.touched();
        int pad = getLowestTouchedPad(touched);

        if (pad == -1) {
            Serial.println("Please select a location.");
        } else if (pad <= 2) {
            Serial.println("\tBench");
            const char STATION[] = "Bench";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 4) {
            Serial.println("\tSquat-Rack");
            const char STATION[] = "Squat-Rack";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 6) {
            Serial.println("\tTreadmill");
            const char STATION[] = "Treadmill";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 8) {
            Serial.println("\tSwimming Pool");
            const char STATION[] = "Swimming Pool";
            sendGymRequest(STATION, REQUEST_TYPE);
        }

        delay(200);
    }

    if (digitalRead(BUTTON2_PIN) == LOW) {
        Serial.println("Clean-Up");
        const char REQUEST_TYPE[] = "Clean-Up";


        uint8_t touched = cap.touched();
        int pad = getLowestTouchedPad(touched);

        if (pad == -1) {
            Serial.println("Please select a location.");
        } else if (pad <= 2) {
            Serial.println("\tBench");
            const char STATION[] = "Bench";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 4) {
            Serial.println("\tSquat-Rack");
            const char STATION[] = "Squat-Rack";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 6) {
            Serial.println("\tTreadmill");
            const char STATION[] = "Treadmill";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 8) {
            Serial.println("\tSwimming Pool");
            const char STATION[] = "Swimming Pool";
            sendGymRequest(STATION, REQUEST_TYPE);
        }

        delay(200);
    }

    if (digitalRead(BUTTON3_PIN) == LOW) {
        Serial.println("Maintenance");
        const char REQUEST_TYPE[] = "Maintenance";


        uint8_t touched = cap.touched();
        int pad = getLowestTouchedPad(touched);

        if (pad == -1) {
            Serial.println("Please select a location.");
        } else if (pad <= 2) {
            Serial.println("\tBench");
            const char STATION[] = "Bench";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 4) {
            Serial.println("\tSquat-Rack");
            const char STATION[] = "Squat-Rack";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 6) {
            Serial.println("\tTreadmill");
            const char STATION[] = "Treadmill";
            sendGymRequest(STATION, REQUEST_TYPE);
        } else if (pad <= 8) {
            Serial.println("\tSwimming Pool");
            const char STATION[] = "Swimming Pool";
            sendGymRequest(STATION, REQUEST_TYPE);
        }

        delay(200);
    }
}
