#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "DIGIFIBRA-PLUS-xGyF";
const char* password = "FtdHxfuKbk";
const char* TOPIC = "/SETR/2026/14/";

WiFiClient wifi;
PubSubClient mqtt(wifi);

void setup() {
  Serial.begin(115200);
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

void loop() {
  if (!mqtt.connected()) {
    mqtt.connect("prueba_equipo_14");
  }
  mqtt.loop();

  if (mqtt.publish(TOPIC, "hola desde el coche")) {
    Serial.println("Mensaje enviado");
  } else {
    Serial.println("Fallo al enviar");
  }
  delay(4000);
}
