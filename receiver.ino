#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <AESLib.h>

// -------- AES --------
AESLib aes;
byte aesKey[16] = { 0x10,0x22,0x33,0x44,0x55,0x66,0x77,0x88,
                    0x90,0xAB,0xBC,0xCD,0xDE,0xEF,0x01,0x02 };

byte aesIv[16]  = { 0x21,0x32,0x43,0x54,0x65,0x76,0x87,0x98,
                    0x09,0xBA,0xCB,0xDC,0xED,0xFE,0x10,0x20 };

// -------- TCA --------
#define TCA_ADDR 0x70
void tcaSelect(uint8_t i){
  Wire.beginTransmission(TCA_ADDR);
  Wire.write(1 << i);
  Wire.endTransmission();
  delay(2);
}

// -------- OLED --------
Adafruit_SSD1306 display(128,64,&Wire,-1);

// -------- LoRa --------
#define SS D8
#define RST D0
#define DIO0 D1

// -------- BUZZER --------
#define BUZZER D4

float gas=0,temp=0,hum=0;
String encText="";
int rssi = 0;
float snr = 0;

void setup(){
  Serial.begin(115200);
  Wire.begin(D2,D3);

  pinMode(BUZZER,OUTPUT);
  digitalWrite(BUZZER,LOW);

  // -------- INIT OLED 1 --------
  tcaSelect(0);
  if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C)){
    Serial.println("OLED1 FAIL");
    while(1);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("OLED1 OK");
  display.display();
  delay(1000);

  // -------- INIT OLED 2 --------
  tcaSelect(1);
  if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C)){
    Serial.println("OLED2 FAIL");
    while(1);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("OLED2 OK");
  display.display();
  delay(1000);

  // -------- LoRa --------
  LoRa.setPins(SS,RST,DIO0);
  if(!LoRa.begin(433E6)){
    Serial.println("LoRa FAIL");
    while(1);
  }
  LoRa.setSyncWord(0xF3);

  Serial.println("RX READY");
}

void loop(){

  int packetSize = LoRa.parsePacket();

  if(packetSize){
    byte buf[64];
    int len = LoRa.readBytes(buf, packetSize);

    encText="";
    for(int i=0;i<len;i++){
      if(buf[i]<16) encText+="0";
      encText+=String(buf[i],HEX);
    }

    byte decrypted[64];
    aes.decrypt(buf,len,decrypted,aesKey,128,aesIv);

    char out[64];
    memcpy(out,decrypted,len);
    out[len]='\0';

    sscanf(out,"%f,%f,%f",&gas,&temp,&hum);

    rssi = LoRa.packetRssi();
    snr  = LoRa.packetSnr();
  }

  // -------- BUZZER --------
  digitalWrite(BUZZER, gas > 350);

  // ================= OLED 1 (DATA) =================
  tcaSelect(0);

  display.clearDisplay();
  display.setCursor(0,0);
  display.println("DECRYPTED");

  display.setCursor(0,14);
  display.print("Gas: "); display.println(gas);

  display.setCursor(0,26);
  display.print("Temp: "); display.println(temp);

  display.setCursor(0,38);
  display.print("Hum: "); display.println(hum);

  display.display();

  // ================= OLED 2 (LORA) =================
  tcaSelect(1);

  display.clearDisplay();
  display.setCursor(0,0);
  display.println("LORA + ENC");

  display.setCursor(0,12);
  display.print("RSSI: "); display.println(rssi);

  display.setCursor(0,22);
  display.print("SNR : "); display.println(snr);

  display.setCursor(0,32);
  display.print("SIG : ");
  if(rssi>-80) display.println("STRONG");
  else if(rssi>-100) display.println("OK");
  else display.println("WEAK");

  display.setCursor(0,44);
  display.print(encText.substring(0,20));

  display.display();

  delay(200);
}