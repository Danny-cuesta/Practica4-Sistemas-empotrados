# PRÁCTICA 4 - Coche sigue líneas
Realizado por Cristina Tenezaca y Daniela Cuesta.

## OBJETIVO DE LA PŔACTICA

El propósito de esta práctica es programar un coche que siga una línea y la recorra lo más rápido posible, si el robot pierde la línea, deberá buscarla para volkver a ella. Se utilizará la comunicación serie entre ESP32 y Arduino UNO y la comunicación IoT a través de MQTT.  
Por último también debe detercar obstáculos, dicho obstáculo será el final del circuito.

## SENSORES Y MATERIALES UTILIZADOS

• Arduino UNO  
• Led RGB  
• Ultrasonidos  
• Motores x4  
• Infrarrojos  
• Giroscopio  
• ESP32 CAM con Wi-Fi y Bluetooth (integra modulo de cámara)  

## DETALLES DEL CÓDIGO

Tenemos dos códigos, el del **WiFi** para conectar el coche a los datos del móvil y que se puedan mandar los mensajes mediante el tópic, y el de los **sensores del coche** donde se definirá todo el algoritmo sigue líneas.

## VIDEOS DEL FUNCIONAMIENTO



