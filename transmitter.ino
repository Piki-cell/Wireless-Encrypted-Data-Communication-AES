#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <AESLib.h>

// ---------- AES ----------
AESLib aes;
byte aesKey[16] = { 0x10,0x22,0x33,0x44,0x55,0x66,0x77,0x88,
                    0x90,0xAB,0xBC,0xCD,0xDE,0xEF,0x01,0x02 };

byte aesIv[16]  = { 0x21,0x32,0x43,0x54,0x65,0x76,0x87,0x98,
                    0x09,0xBA,0xCB,0xDC,0xED,0xFE,0x10,0x20 };

// ---------- OLED ----------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
#define SDA_PIN D2
#define SCL_PIN D3
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---------- DHT ----------
#define DHTPIN D4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ---------- MQ2 ----------
#define MQ2_PIN A0

// ---------- LoRa ----------
#define SS D8
#define RST D0
#define DIO0 D1

unsigned long lastDHTRead = 0;
const unsigned long DHT_INTERVAL = 2000;

float temp = 0, hum = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  dht.begin();

  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);

  LoRa.setPins(SS, RST, DIO0);
  LoRa.begin(433E6);
  LoRa.setSyncWord(0xF3);

  display.setTextColor(WHITE);
}

void loop() {
  int gasValue = analogRead(MQ2_PIN);

  if (millis() - lastDHTRead >= DHT_INTERVAL) {
    lastDHTRead = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      temp = t;
      hum  = h;
    }
  }

  // -------- ORIGINAL DATA --------
  String plain = String(gasValue) + "," + String(temp) + "," + String(hum);

  char input[64];
  plain.toCharArray(input, 64);

  byte encrypted[64];
  int encLen = aes.encrypt((byte*)input, strlen(input), encrypted, aesKey, 128, aesIv);

  // -------- SEND --------
  LoRa.beginPacket();
  LoRa.write(encrypted, encLen);
  LoRa.endPacket();

  Serial.println("ENC SENT");

  // -------- OLED --------
  display.clearDisplay();

  display.setCursor(0,0);
  display.println("TX NODE");
  display.drawLine(0,10,128,10,WHITE);

  display.setCursor(0,14);
  display.print("Gas : "); display.println(gasValue);

  display.setCursor(0,26);
  display.print("Temp: "); display.print(temp,1); display.println(" C");

  display.setCursor(0,38);
  display.print("Hum : "); display.print(hum,1); display.println(" %");

  display.drawLine(0,50,128,50,WHITE);
  display.setCursor(0,54);
  display.print("AES: OK");

  display.display();

  delay(500);
}