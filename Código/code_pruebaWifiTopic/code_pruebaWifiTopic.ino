#include <WiFi.h>
#include <PubSubClient.h>

//--Para la comunicación
#define RXD2 33
#define TXD2 4

//--Constantes necesarias para conectarse a la red
const char* ssid = "Xiaomi_Cris_Danny";
const char* password = "chookity pah";
const char* TOPIC = "/SETR/2026/14/";

WiFiClient wifi;
PubSubClient mqtt(wifi);

const char* TEAM_NAME = "RAPIDASYFURIOSAS";
const char* TEAM_ID   = "14";

String line = ""; //--> Variable para procesar la palabra que llegue por el Serial monitor y montar un mensaje u otro
bool avisado = false; // --> Avisa cuando el esp32 está preparado

//---------------------------------------------------------------------------------------------------------------------------------


//--FUNCIÓN DE INICIO
void setup() {

  Serial.begin(9600);
  //--Para la comunicación con el arduino UNO
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  //--Conectarse al wifi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());
  mqtt.setServer("193.147.79.117", 21883);

}


//---------------------------------------------------------------------------------------------------------------------------------


//--FUNCIÓN BUCLE
void loop() {

  //--Comprobar si se ha conectado
  if (!mqtt.connected()) {
    mqtt.connect("prueba_equipo_14");
  }
  mqtt.loop();

  //--Si se ha conectado correctamente avisa al Arduino
  if (mqtt.connected() && !avisado) {
    Serial2.println("READY");
    avisado = true;
  }

  //--Comprobar constantemente si datos pendientes de leer en el puerto serie
  while(Serial2.available()){
    char c = Serial2.read(); //--> Guardar el caracter que reciba en cada vuelta

    if (c == '\n') { //--> Si es un salto de línea, se ha llegado al final
      procesarLinea(line);
      line = ""; //--> Fin de la linea
    }
    else {
      line += c; //--> Montar la linea
    }
  }

}


//---------------------------------------------------------------------------------------------------------------------------------


//--Función para procesar la línea que llegue por el Serial monitor
void procesarLinea(String word){

  word.trim(); //--> Quita espacios y sobrantes

  //--MENSAJE DE INICIO DE LA VUELTA
  if (word == "START_LAP"){
    sendSimple("START_LAP");
  }

  //--MENSAJE DE FIN DE LA VUELTA
  else if(word == "END_LAP"){
    sendTime("END_LAP", 0); //--> * Cambiar *
  }

  //--MENSAJE DE OBSTÁCULO DETECTADO
  else if(word == "OBSTACLE_DETECTED"){
    sendDistance(0); //--> * Cambiar *
  }

  //--MENSAJE DE LÍNEA PERDIDA
  else if(word == "LINE_LOST"){
    sendSimple("LINE_LOST");
  }

  //--MENSAJE DE PING
  else if(word == "PING"){
    sendTime("PING", 0); //--> * Cambiar *
  }

  else{}

}


//---------------------------------------------------------------------------------------------------------------------------------


//--MONTAMOS Y PUBLICAMOS LOS MENSAJES


//--Función para enviar un mensaje sin valores
void sendSimple(const char* action){

  char message[160]; //--> Reservar memoria para el mensaje

  //--Montar el mensaje simple
  snprintf(message, sizeof(message), "\n{\n\"team_name\":\"%s\",\n\"id\":\"%s\",\n\"action\":\"%s\"\n}\n", TEAM_NAME, TEAM_ID, action);

  mqtt.publish(TOPIC, message); //--> Publicar el mensaje

}


//--Función que monta el mensaje con valor extra: tiempo
void sendTime(const char* action, unsigned long tiempo) {

  //--Mismo procedimiento que la función anterior

  char message[180];
  snprintf(message, sizeof(message), "\n{\n\"team_name\":\"%s\",\n\"id\":\"%s\",\n\"action\":\"%s\",\n\"time\":%lu\n}\n", TEAM_NAME, TEAM_ID, action, tiempo);
  mqtt.publish(TOPIC, message);

}


//--Función que monta el mensaje con valor extra: distancia (el del obstáculo detectado)
void sendDistance(unsigned long distancia) {

  char message[180];
  snprintf(message, sizeof(message), "\n{\n\"team_name\":\"%s\",\n\"id\":\"%s\",\n\"action\":\"OBSTACLE_DETECTED\",\n\"distance\":%lu\n}\n", TEAM_NAME, TEAM_ID, distancia);
  mqtt.publish(TOPIC, message);

}

