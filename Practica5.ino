#define BLYNK_TEMPLATE_ID "TMPL2jgjmQPGF"
#define BLYNK_TEMPLATE_NAME "Lab2Movimiento"
#define BLYNK_AUTH_TOKEN "fpHZYImAREEXE3GH52sslcgdxfSL1joQ"


#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Karen_Wifi";
char pass[] = "1402151022";

// Pinos para el sensor PIR, LED y zumbador
   // LED
const int lz = 12; // Zumbador
const int pinPIR = 14;   // Sensor PIR

// Variables de control
bool systemEnabled = false;  // Controla si el sistema está activado por el switch

BLYNK_WRITE(V0)  // Control del sistema con el switch (V0)
{
  systemEnabled = param.asInt();  // Si el switch está en "ON", el sistema se activa (1)
 
  // Si el switch está en "OFF", apaga todo
  if (!systemEnabled) {
    digitalWrite(lz, LOW);
    Blynk.virtualWrite(V1, LOW); // Apaga el LED en la app
  }
}

void setup() {

  Serial.begin(115200);
 

  pinMode(lz, OUTPUT);
  pinMode(pinPIR, INPUT);


  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
 
 
  // Configura el LED y el zumbador en la app Blynk
  Blynk.virtualWrite(V1, LOW);  // Apaga el LED en la app al inicio
}

void loop() {
  // Lee el estado del sensor PIR
  int sensorValue = digitalRead(pinPIR);
 
  // Si el sistema está habilitado por el switch
  if (systemEnabled) {
    // Si hay movimiento, enciende el LED y el zumbador
    if (sensorValue == HIGH) {
      digitalWrite(lz, HIGH);    // Enciende el LED
      Blynk.virtualWrite(V1, HIGH);  // Enciende el LED en la app
    }
  }


  Blynk.run();
}