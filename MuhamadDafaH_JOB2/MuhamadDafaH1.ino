#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL681w4nXoP"
#define BLYNK_TEMPLATE_NAME "New Template"
#define BLYNK_AUTH_TOKEN "0or4eaXamTkNDUXWRt9Ry_NkO4IMy169"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "elektro";
char pass[] = "bekasi123";

#define relay1 D0
#define relay2 D1
#define toggle1 D5
#define toggle2 D6
#define toggle3 D7

int nilaiT1, nilaiT2, nilaiT3;

BlynkTimer timer;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  pinMode(toggle1, INPUT);
  pinMode(toggle2, INPUT);
  pinMode(toggle3, INPUT);

  timer.setInterval(1000L, kirimData);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

BLYNK_WRITE(V0) {
  int nilai1 = param.asInt();
  digitalWrite(relay1, nilai1);
  Serial.print("V0: ");
  Serial.println(nilai1);
}
BLYNK_WRITE(V1) {
  int nilai2 = param.asInt();
  digitalWrite(relay2, nilai2);
  Serial.print("V0: ");
  Serial.println(nilai2);
}


void kirimData(){
  nilaiT1= digitalRead(toggle1);
  nilaiT2= digitalRead(toggle2);
  nilaiT3= digitalRead(toggle3);

  if (nilaiT1 == 1){
    Blynk.virtualWrite(V5, 1);
    Blynk.virtualWrite(V2, "Pintu Terbuka");
  }else{
    Blynk.virtualWrite(V5, 0);
    Blynk.virtualWrite(V2, "Pintu Tertutup");
  }
  if (nilaiT2 == 1){
    Blynk.virtualWrite(V6, 1);
    Blynk.virtualWrite(V3, "Pintu Belakang Terbuka");
  }else{
    Blynk.virtualWrite(V6, 0);
    Blynk.virtualWrite(V3, "Pintu Belakang Tertutup");
  }


Serial.print(" nilai T1 :");
Serial.println(nilaiT1);


Serial.print(" nilai T2 :");
Serial.println(nilaiT2);


Serial.print(" nilai T3 :");
Serial.println(nilaiT3);

}

void loop() {
  // put your main code here, to run repeatedly:
    if (nilaiT3 == 1){
    Blynk.virtualWrite(V7, 1);
    Blynk.virtualWrite(V4, "jendela Terbuka");
  }else{
    Blynk.virtualWrite(V7, 0);
    Blynk.virtualWrite(V4, "jendela  Tertutup");
  }

  Blynk.run();
  timer.run();
}
