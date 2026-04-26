/*
Tachometer sketch made for ESP32 in 2026 by Conny
https://github.com/cunzulatu/ESP32-Tachometer
Nothing special, simple sketch to accurately read anything from 50rpm to 30k rpm.
Feel free to use it in any of your project, i am uploading it on git just to have it saved
for my future projects involving automotive and bike rpm reading if my laptop SSD would ever fail.
Made to be as accurate as possible, you can tweak the variables to get faster reading or smoother etc.
Enjoy!

Made on Arduino IDE 2.3.8, ESP32 Core 3.3.8
Last updated 26 April 2026 19:28
*/

#include <Arduino.h>

#define ONLY_ON_CHANGE     //if uncommented, rpm will print on serial only if differ from the last reading.        


const int      PIN_INPUT   = 8;       //external trigger input put
const int      AVG_PULSES  = 2;       //2 pulses average for smoother reading. higher=smoother=slower
const uint32_t DEBOUNCE_US = 2000;    //debounce over 30krpm
const uint32_t TIMEOUT_US  = 1200000; //0rpm if read under 50rpm
const uint32_t UPDATE_US   = 50000;   //every 50ms

volatile uint32_t lastMicros = 0, duration = 0;
volatile int pulseCount = 0;
float currentRPM = 0; //THIS IS THE FLOAT RPM VALUE UPDATED EVERY LOOP
uint32_t lastUpdate = 0;
int lastPrintedRPM = -1;              

portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

void IRAM_ATTR isr() {
  uint32_t now = micros();
  uint32_t diff = now - lastMicros;
  if (diff > DEBOUNCE_US) {
    duration += diff;
    lastMicros = now;
    pulseCount++;
  }
}

void handleRPM() {
  uint32_t now = micros();
  if (pulseCount >= AVG_PULSES) {
    portENTER_CRITICAL(&mux);
    float avgDuration = (float)duration / pulseCount;
    pulseCount = 0;
    duration = 0;
    portEXIT_CRITICAL(&mux);
    currentRPM = 60000000.0 / avgDuration; //THIS IS THE FLOAT RPM VALUE UPDATED EVERY LOOP
  }
  if (now - lastMicros > TIMEOUT_US) currentRPM = 0;
}

void handleSerial() {
  uint32_t now = micros();
  if (now - lastUpdate >= UPDATE_US) {
    int rpmToInt = (int)currentRPM;  //THIS IS THE INT RPM VALUE UPDATED EVERY LOOP
    #ifdef ONLY_ON_CHANGE
      if (rpmToInt == lastPrintedRPM) return;
      lastPrintedRPM = rpmToInt;
    #endif
    lastUpdate = now;
    Serial.printf("RPM:%d\n", rpmToInt);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_INPUT, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_INPUT), isr, FALLING);
  Serial.printf("ESP32 Tacho ready. GPIO%d. Avg:%d pulses.\n", PIN_INPUT,AVG_PULSES);
}

void loop() {
  handleRPM();
  handleSerial();
}
