# ESP32-Tachometer
**A lightweight, accurate tachometer sketch for ESP32 (2026)**

Created by **Conny**, this sketch is designed for high-precision RPM monitoring, specifically optimized for automotive and motorcycle applications. It handles a wide range of frequencies, from a low idle of **50 RPM** up to a racing-grade **30,000 RPM**.

## 🚀 Features
* **High Dynamic Range:** Accurate readings from 50 to 30,000 RPM.
* **Fully Configurable:** Easily tweak debounce, averaging, and timeouts to suit your specific sensor or engine.
* **Efficiency:** Uses hardware interrupts and microsecond-precision timing for minimal CPU overhead.
* **Professional Logic:** Includes a "Serial-on-change" mode to keep the serial monitor clean.

## 🛠️ Hardware Setup
- **Microcontroller:** ESP32 (any variant).
- **Signal Input:** Connect your RPM trigger (VR Sensor,Hall sensor, Optocoupler, etc.) to **GPIO 8**.
- **Input Type:** Default is `INPUT_PULLUP`.

---
*Safe riding and happy coding!*
