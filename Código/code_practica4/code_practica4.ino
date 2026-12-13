//--PRÁCTICA 4 - SISTEMAS EMPOTRADOS

#include "FastLED.h"
#include <WiFi.h> 
#include <PubSubClient.h>


//--WIFI
//#define EAP_ANONYMOUS_IDENTITY "20220719anonymous@urjc.es"
//#define EAP_IDENTITY "d.cuesta.2024@alumnos.urjc.es"
//#define EAP_PASSWORD ""
//#define EAP_USERNAME "d.cuesta.2024@alumnos.urjc.es"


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
#define PIN_ITR20001_LEFT   3
#define PIN_ITR20001_MIDDLE 2
#define PIN_ITR20001_RIGHT  1
#define UMBRAL_INFRARROJO 540

//--SENSOR ULTRASONIDOS
#define TRIG_PIN 13  
#define ECHO_PIN 12  


//SSID NAME
//const char* ssid = "eduroam"; // eduroam SSID

const char* ssid = "DIGIFIBRA-PLUS-xGyF";
const char* password = "FtdHxfuKbk";

const char* TEAM_NAME = "RAPIDASYFURIOSAS";
const char* TEAM_ID   = "14";
const char* TOPIC     = "/SETR/2026/14/";  

WiFiClient wifi;
PubSubClient mqtt(wifi);

void initWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.print("RRSI: ");
  Serial.println(WiFi.RSSI());
}


//---------------------------------------------------------------------------------------------------------------------------------


//--FUNCIÓN DE INICIO
void setup() {

  //Serial.begin(9600);
  //--Definir variables de MOTORES
  pinMode(PIN_Motor_STBY, OUTPUT);
  pinMode(PIN_Motor_AIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMA, OUTPUT);
  pinMode(PIN_Motor_BIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMB, OUTPUT);
  


  //--WIFI

  Serial.begin(115200);

  delay(1000);
  Serial.println("ARRANCO");

  initWiFi();
  mqtt.setServer("193.147.79.117", 21883);

  //--Eduroam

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

  //yield(); //--> wifi eduroam

  //--WIFI

  if (!mqtt.connected()) { //--> Si no está conectado al broker, se conecta
    mqtt.connect("prueba_equipo_14");
  }
  mqtt.loop(); //--> Mantiene viva la conexión y atiende lo que llegue
  mqtt.publish(TOPIC, "hola desde el coche"); //--> Envía el mensaje al topic
  Serial.println("Mensaje enviado");
  delay(4000);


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

  bool izqNegro = izq > UMBRAL_INFRARROJO;
  bool cenNegro = cen > UMBRAL_INFRARROJO;
  bool derNegro = der > UMBRAL_INFRARROJO;



}

