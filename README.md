# ESP32 MQTT Wokwi Project

Project Cyber-Physical System berbasis ESP32 menggunakan MQTT, DHT11, LED, dan buzzer.

## Fitur

- ESP32 terhubung ke broker `broker.emqx.io`
- Subscribe ke topic `ESP32/LED` dan `ESP32/BUZZER`
- Publish suhu ke `ESP32/SUHU`
- Publish kelembapan ke `ESP32/KELEMBAPAN`
- LED menyala jika payload `1`, mati jika payload `0`
- Buzzer menyala selama 3 detik jika payload `1`
- Data DHT dikirim setiap 5 detik
