#include <SPI.h>
#include "protocentral_afe44xx.h"

#define AFE44XX_CS_PIN 7
#define AFE44XX_PWDN_PIN 4
#define AFE44XX_INTNUM 0

AFE44XX afe44xx(AFE44XX_CS_PIN, AFE44XX_PWDN_PIN);

afe44xx_data afe44xx_raw_data;
int32_t heart_rate_prev = 0;
int32_t spo2_prev = 0;
unsigned long previousTime = 0;


// // ---------------- Pin Definitions ----------------
#define LED_ALM_PIN 8   // LED Alarm pin from AFE4490
#define DIAG_ALM_PIN 9  // Diagnostic Alarm pin
#define PD_ALM_PIN 10   // Photodiode Alarm pin

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);

  pinMode(LED_ALM_PIN, INPUT);
  pinMode(DIAG_ALM_PIN, INPUT);
  pinMode(PD_ALM_PIN, INPUT);
  Serial.println("Intilaziting AFE44xx.. ");
  SPI.begin();
  afe44xx.afe44xx_init();
  Serial.println("Inited...");
  Serial.println("AFE4490 Finger & Probe Detection Started...");
}

void loop() {
  unsigned long currentMillis = millis();
  delay(8);
  // Read AFE4490 data (raw + calculated values)
  afe44xx.get_AFE44XX_Data(&afe44xx_raw_data);
  // ---------------- Raw Data Debug ----------------
  if (currentMillis - previousTime >= 1000) {
    previousTime = currentMillis;
    Serial.print("Raw RED: ");
    Serial.println(afe44xx_raw_data.RED_data);
    if (afe44xx_raw_data.RED_data == 2096921) {
      Serial.println("NOT Detected ");
    } else if (afe44xx_raw_data.RED_data > 100000) {
      Serial.println("Finger Detected ");
    }
  }

  // ---------------- SpO2 + HR Calculation ----------------
  if (afe44xx_raw_data.buffer_count_overflow) {
    if (afe44xx_raw_data.spo2 == -999 && afe44xx_raw_data.RED_data < 2000) {
      Serial.println("Probe Disconnected!");
    } else if ((heart_rate_prev != afe44xx_raw_data.heart_rate) || (spo2_prev != afe44xx_raw_data.spo2)) {
      heart_rate_prev = afe44xx_raw_data.heart_rate;
      spo2_prev = afe44xx_raw_data.spo2;

      Serial.print("SpO2 : ");
      Serial.print(afe44xx_raw_data.spo2);
      Serial.print("% , Pulse Rate : ");
      Serial.print(afe44xx_raw_data.heart_rate);
      Serial.println(" bpm");
    }
  }

  // // ---------------- Alarm Handling ----------------
  // int ledAlm = digitalRead(LED_ALM_PIN);
  // int diagAlm = digitalRead(DIAG_ALM_PIN);
  // int pdAlm = digitalRead(PD_ALM_PIN);

  // if (ledAlm == LOW) {
  //   Serial.println("LED_ALM Triggered");
  // }
  // if (diagAlm == LOW) {
  //   Serial.println("DIAG_ALM Triggered");
  // }
  // if (pdAlm == LOW) {
  //   Serial.println("PD_ALM Triggered");
  // }
}
