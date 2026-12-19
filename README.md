# PRÁCTICA 4 - Coche sigue líneas
Realizado por Cristina Tenezaca y Daniela Cuesta.

## OBJETIVO DE LA PŔACTICA

El propósito de esta práctica es programar un coche que siga una línea y la recorra lo más rápido posible, si el robot pierde la línea, deberá parar o buscarla para volver a ella. Se utilizará la comunicación serie entre ESP32 y Arduino UNO y la comunicación IoT a través de MQTT.  
Por último también debe detercar obstáculos, dicho obstáculo será el final del circuito.

## SENSORES Y MATERIALES UTILIZADOS
 
• Arduino UNO  
• Led RGB  
• Ultrasonidos  
• Motores x4  
• Infrarrojos  
• Giroscopio  
• ESP32 CAM con Wi-Fi y Bluetooth

## DETALLES DEL CÓDIGO

Tenemos dos códigos, el del **Esp32**, donde estará toda la conexión por WiFi por la red para que se puedan mandar los mensajes mediante el tópic, y el del **Arduino** donde se leerán los sensores del coche y se definirá todo el algoritmo sigue líneas.

### • ESP32
Definimos todas las constantes necesarias para conectarnos a la red. Para la comunicación con el arduino necesitamos Serial2. Por otro lado, en el bucle loop, comprobamos si se ha conectado, y verificamos constantemente si le han llegado caracteres desde el arduino por el serial monitor, procesa la palabra y en función del comando que se trate, mandamos un mensaje u otro por el MQTT.

### • ARDUINO


### MENSAJES REALIZADOS

Todo evento que le pase al coche o lo que detecte, lo comunicará por mensaje desde el código del Arduino al Esp32, mediante la **comunicación Serial** y también necesitamos la **comunicación IoT** con MQTT para que los mensajes se envíen desde la terminal (que funcionará como servidor) y que el coche se pueda comunicar desconectado.

**- INICIO**  
Al inicio de la vuelta manda un mensaje de que ha comenzado el circuito, lo manda una única vez por vuelta, hasta que vuelve a empezar.


**- OBSTÁCULO DETECTADO**  
Cuando detecta algo a menos de 10 cm, se para y manda un mensaje para avisar al servidor.


**- LÍNEA PERDIDA**  
Avisa cuando pierde la línea y en nuestro caso, se para.


**- FINAL**  
Cuando ha detectado un obstáculo, lo toma como que ya ha terminado el circuito y también se para.


## VIDEOS Y PRUEBAS DEL FUNCIONAMIENTO



