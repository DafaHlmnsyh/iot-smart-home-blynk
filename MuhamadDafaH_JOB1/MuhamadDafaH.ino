#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL6x03Mu-01"
#define BLYNK_TEMPLATE_NAME "New Template 1"
#define BLYNK_AUTH_TOKEN "VxZm7Smw7fzXBLhr4Z0dqN6RngBARf5L"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid [] = "elektro";
char pass [] = "bekasi123";

#include <LiquidCrystal_I2C.h>
#include "DHT.h"

BlynkTimer timer;
#define DHTPIN D5
#define DHTTYPE DHT11
#define buzzer D0

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 20, 4);

int setpoin, enable;
float t, h;

void setup() {
  Serial.begin(9600);

  pinMode(buzzer, OUTPUT);
  lcd.init();
  lcd.backlight();
  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(1000L, kirimData);
}
BLYNK_WRITE(V3){
  enable = param.asInt();
  Serial.print ("V3:");
  Serial.print(enable);
}
BLYNK_WRITE(V2){
  setpoin = param.asInt();
  Serial.print("V2:");
  Serial.print(setpoin);
}

void kirimData(){
  Blynk.virtualWrite(V5, "Halo ini project Saya Muhamad Dafa H");

  h = dht.readHumidity();
  t = dht.readTemperature();
  Serial.print("Temperature: ");
  Serial.println(t);
  Blynk.virtualWrite(V0,t);
  lcd.setCursor(0,0);
  lcd.print("t:");
  lcd.print(t);

  Serial.print("Humidity: ");
  Serial.println(h);
  Blynk.virtualWrite(V1, h);
  lcd.setCursor(9,0); 
  lcd.print("H:");
  lcd.print(h);

  lcd.setCursor(0,1);
  lcd.print("S:");
  lcd.print(setpoin);
  lcd.print("   ");

  if (t > setpoin && enable ==1 ){
    digitalWrite(buzzer, 1);
    Blynk.virtualWrite(V4,1);
    lcd.setCursor(11,1);
    lcd.print("e=ON ");
  }else{
    digitalWrite(buzzer, 0);
    Blynk.virtualWrite(V4,0);
    lcd.setCursor(11,1);
    lcd.print("e=OFF");
  }

  if (enable==1){
    lcd.setCursor(5,1);
    lcd.print("b:ON ");
  }else{
    lcd.setCursor(5,1);
    lcd.print("b:OFF");
  }

}

void loop() {
  Blynk.run();
  timer.run();

}
