//--PRÁCTICA 4 - SISTEMAS EMPOTRADOS

#include "FastLED.h"
#include <WiFi.h> 


//--WIFI
#define EAP_ANONYMOUS_IDENTITY "20220719anonymous@urjc.es"
#define EAP_IDENTITY "d.cuesta.2024@alumnos.urjc.es"
#define EAP_PASSWORD ""
#define EAP_USERNAME "d.cuesta.2024@alumnos.urjc.es"

//--LEDs
#define PIN_RBGLED 4
#define NUM_LEDS 1

//--MOTORES
#define PIN_Motor_STBY 3 //--> Enable/Disable motor control
                         //       HIGH: motor control enabled
                         //       LOW: motor control disabled
// Group A Motors (Right Side)
#define PIN_Motor_AIN_1 7 //--> Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_PWMA 5 //--> Analog output [0-255]. It provides speed
// Group B Motors (Left Side)
#define PIN_Motor_BIN_1 8 //--> Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_PWMB 6 //--> Analog output [0-255]. It provides speed

//--SENSOR INFRARROJO
#define PIN_ITR20001_LEFT   A2
#define PIN_ITR20001_MIDDLE A1
#define PIN_ITR20001_RIGHT  A0

//--SENSOR ULTRASONIDOS
#define TRIG_PIN 13  
#define ECHO_PIN 12  


//SSID NAME
const char* ssid = "eduroam"; // eduroam SSID


//---------------------------------------------------------------------------------------------------------------------------------


//--FUNCIÓN DE INICIO
void setup() {

  Serial.begin(9600);
  //--Definir variables de MOTORES
  pinMode(PIN_Motor_STBY, OUTPUT);
  pinMode(PIN_Motor_AIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMA, OUTPUT);
  pinMode(PIN_Motor_BIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMB, OUTPUT);

  //--WIFI
  //Serial.begin(115200);
  //delay(10);
  //Serial.print(F("Connecting to network: "));
  //Serial.println(ssid);
  //WiFi.disconnect(true); 

  //WiFi.begin(ssid, WPA2_AUTH_PEAP, EAP_IDENTITY, EAP_USERNAME, EAP_PASSWORD); 

  //while (WiFi.status() != WL_CONNECTED) {
  //  delay(500);
  //  Serial.print(F("."));
  //}
  //Serial.println("");
  //Serial.println(F("WiFi is connected!"));
  //Serial.println(F("IP address set: "));
  //Serial.println(WiFi.localIP()); //print LAN IP

}


//---------------------------------------------------------------------------------------------------------------------------------


//--FUNCIÓN BUCLE
void loop() {

  yield(); //--> wifi

  digitalWrite(PIN_Motor_STBY, HIGH); //--> Enable

  //--Motores activos (izquierdo y derecho)
  //digitalWrite(PIN_Motor_AIN_1, HIGH);
  //digitalWrite(PIN_Motor_PWMA, HIGH);
  //digitalWrite(PIN_Motor_BIN_1, HIGH);
  //digitalWrite(PIN_Motor_PWMB, HIGH);


  //--Infrarrojos
  int izq = analogRead(PIN_ITR20001_LEFT);
  int cen = analogRead(PIN_ITR20001_MIDDLE);
  int der = analogRead(PIN_ITR20001_RIGHT);

  Serial.print("Izq: ");  Serial.print(izq);
  Serial.print("  Cen: "); Serial.print(cen);
  Serial.print("  Der: "); Serial.println(der);

  delay(200);


}
