# Krishi Salahe – Smart Agriculture Advisor (Wokwi + Web)

Smart irrigation advisor and ESP32 Wokwi simulation connected via Firebase Realtime Database.

## Files
- `index.html` – Web dashboard, crop selector, Bidar weather advice (Open-Meteo), and virtual field simulator.
- `sketch.ino` – ESP32 firmware reading moisture (GPIO 34) and DHT22 temperature (GPIO 15), controlling the pump relay (GPIO 26), and syncing with Firebase.
- `diagram.json` – Wokwi circuit wiring.
- `libraries.txt` – Wokwi library dependencies (`DHT sensor library`, `Adafruit Unified Sensor`).
- `api/crops.json` – Static JSON endpoint listing crop thresholds and Firebase endpoints.

## Real-Time API Endpoints (Firebase RTDB)
Base URL: `https://krishi-salahe-default-rtdb.asia-southeast1.firebasedatabase.app`

- `GET /field1.json` / `PUT /field1.json` – Live or simulated field state:
  ```json
  { "moisture": 40, "temp": 30.0, "pump": false, "crop": "Tur" }
  ```
- `GET /control/cropIndex.json` / `PUT /control/cropIndex.json` – Active crop index (`0` = Tur, `1` = Jowar, `2` = Chickpea, `3` = Sugarcane).
