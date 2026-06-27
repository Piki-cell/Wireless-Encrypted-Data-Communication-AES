# Wireless Encrypted Data Communication using AES Algorithm

## 📖 Overview

This project implements a secure wireless communication system using **AES-128 encryption** and **LoRa RA-02** modules.

Environmental data collected from sensors is encrypted before transmission and decrypted successfully at the receiver, ensuring secure and reliable communication for IoT applications.

---

## 🚀 Features

- AES-128 Encryption
- LoRa 433 MHz Wireless Communication
- Secure End-to-End Data Transmission
- Real-Time Environmental Monitoring
- OLED Display Interface
- Gas Detection using MQ2 Sensor
- Temperature & Humidity Monitoring using DHT11
- Buzzer Alert System

---

## 🛠 Hardware Components

- NodeMCU ESP8266
- LoRa RA-02 (SX1278)
- DHT11 Sensor
- MQ2 Gas Sensor
- OLED SSD1306 Displays
- TCA9548A I2C Multiplexer
- Buzzer

---

## 💻 Software Used

- Arduino IDE
- Embedded C++
- AESLib
- LoRa Library
- Adafruit SSD1306 Library
- SPI Library
- Wire Library

---

## 📂 Repository Contents

- `transmitter.ino` – Transmitter Node
- `receiver.ino` – Receiver Node
- `Project_Report.pdf` – Project documentation

---

## ⚙️ Working Principle

1. Sensors collect environmental data.
2. Data is encrypted using AES-128.
3. Encrypted data is transmitted via LoRa.
4. Receiver decrypts the received packet.
5. Sensor values are displayed on OLED displays.
6. Buzzer activates when the gas level exceeds the threshold.

---

## 📊 Results

- Secure AES-128 encrypted communication
- Successful LoRa transmission
- Accurate decryption at the receiver
- Real-time sensor monitoring
- Stable wireless communication

---

## 👩‍💻 Authors

- Harshita Choudhury
- Adarsh R
- Mukesh

---

## 📄 License

This project is licensed under the MIT License.
