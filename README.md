# PRÁCTICA 4 - Coche sigue líneas
Realizado por Cristina Tenezaca y Daniela Cuesta.

## OBJETIVO DE LA PŔACTICA 

El propósito de esta práctica es programar un coche que siga una línea y la recorra lo más rápido posible, si el robot pierde la línea, deberá parar o buscarla para volver a ella. Se utilizará la comunicación serie entre ESP32 y Arduino UNO y la comunicación IoT a través de MQTT.  
Por último también debe detercar obstáculos, dicho obstáculo será el final del circuito. 

## SENSORES Y MATERIALES UTILIZADOS 
   
• Arduino UNO  
• Led RGB  
• Ultrasonidos  
• Motores x4 (por cada rueda)  
• Infrarrojos  
• ESP32 CAM con Wi-Fi y Bluetooth  

(El coche también contiene giroscopio y más sensores extras, pero no son imprescindibles para el funcionamiento de esta práctica).

## DETALLES DEL CÓDIGO 

Tenemos dos códigos, el del **Esp32**, donde estará toda la conexión por **WiFi** por la red para que se puedan mandar los mensajes mediante el tópic, y el del **Arduino** donde se leerán los **sensores del coche** y se definirá todo el algoritmo sigue líneas. 

### • ESP32
Definimos todas las constantes necesarias para conectarnos a la red. Para la comunicación con el arduino necesitamos Serial2.  
Por otro lado, en el bucle loop, comprobamos si se ha conectado, y verificamos constantemente si le han llegado caracteres desde el arduino por el serial monitor, procesa la palabra y en función del comando que se trate, mandamos un mensaje u otro por el MQTT (a la terminal). 

Los distintos mensajes están separados por funciones dependiendo de si dicho mensaje contiene valores extra, como tiempo o distancia, o de si es simple.

### • ARDUINO
Primero verificamos si se ha conectado correctamente el Esp32, después mandamos un Serial.print con el inicio de vuelta para que el otro código pueda montar el mensaje.  
Por otro lado, mediante los tres sensores infra-rojos de la parte de abajo, detecta la línea, y definimos una función a parte donde se activarán los motores de las ruedas izquierdas o derechas en función de la velocidad que le llegue de cada una.  
Por otro lado, en el loop mientras no llegue al final, evaluaremos cada situación; cuando detecta un obstáculo se para, cuando detecta la línea la seguirá y en función de su desviación, corregirá el giro, y por último si no detecta ni línea ni obstáculo tratará de buscarla desde el último "error", es decir, donde perdió la línea.  
Mediante el sensor de ultrasonidos, detectará los obstáculos.

**ALGORITMO SIGUE LÍNEAS - P**  
Hemos implementado la parte **P** del algoritmo **PID** para que el coche gire en función de lo que se ha desviado de la línea, es decir, su error. Debe realizar un giro PROPORCIONAL a su desviación, esto sirve para que el coche vaya mucho más fluido y que él, autónomamente, sea capaz de corregir los errores de movimiento.

Por otro lado, el robot debe tener el led verde encendido en todo momento y si pierde la línea tendrá que ponerse en rojo.
 
### MENSAJES REALIZADOS

Todo evento que le pase al coche o lo que detecte, lo comunicará por mensaje desde el código del Arduino al Esp32, mediante la **comunicación Serial** y también necesitamos la **comunicación IoT** con MQTT para que los mensajes se envíen desde la terminal (que funcionará como servidor) y que el coche se pueda comunicar desconectado.

**- INICIO**  
Al inicio de la vuelta manda un mensaje de que ha comenzado el circuito, lo manda una única vez por vuelta, hasta que vuelve a empezar.


**- OBSTÁCULO DETECTADO**   
Cuando detecta algo a menos de 8 cm, se para y manda un mensaje para avisar al servidor.

 
**- LÍNEA PERDIDA**  
Avisa cuando pierde la línea e intenta buscarla desde el punto en el que se quedó.

**- PING**  
Cada 4 segundos se irá informando que el robot sigue operativo y funcionando hasta que llegue al final de la vuelta.


**- FINAL**  
Cuando ha detectado un obstáculo, lo toma como que ya ha terminado el circuito y también se para.


## VIDEOS Y PRUEBAS DEL FUNCIONAMIENTO

Vamos a poner algunos videos de las pruebas de funcionamiento de nuestro algoritmo con una captura de pantalla de la distancia a la que se quedó el coche del obstáculo al finalizar y la duración de su vuelta para comparar cada uno.

### Prueba 1:

https://github.com/user-attachments/assets/5627457f-45c6-4db8-8733-f35caa724c13

<img width="350" height="365" alt="image" src="https://github.com/user-attachments/assets/2445928b-cdfa-47b5-a8e9-dce8686e08fb" />

### Prueba 2:

https://github.com/user-attachments/assets/225c005c-a770-4e11-9a6b-509eb04c34a2

<img width="350" height="365" alt="image" src="https://github.com/user-attachments/assets/55d69801-c13f-4188-9384-9631a3c243ee" />

### Prueba 3:

https://github.com/user-attachments/assets/f9321eda-e925-4793-94b0-9ee4b48c0596

<img width="350" height="365" alt="image" src="https://github.com/user-attachments/assets/ffb65acd-f959-4d88-8ebc-8fc1192719a4" />

En estas prueba funciona correectamente.


### Prueba 4 - Fallida:

https://github.com/user-attachments/assets/d1dc0d4c-2583-4ed9-8160-b1301672f8c2

<img width="350" height="365" alt="image" src="https://github.com/user-attachments/assets/1b47015d-4999-4918-99f6-24bc3df0c7fc" />

Se ha bloqueado al perder la línea.


### Prueba 5 - Error de giro, pero completado:

https://github.com/user-attachments/assets/5a1ab0e9-cb6c-4ae3-99a8-7574fa23c9fb

<img width="350" height="365" alt="image" src="https://github.com/user-attachments/assets/485d2661-89c7-46f7-8884-58a16b476f44" />

Realiza la vuelta entera al tiempo, pero se confunde al girar.


### Otra prueba alternativa:

https://github.com/user-attachments/assets/ba720845-6cd8-49a2-8db4-60644ff6e8ae

<img width="368" height="352" alt="image" src="https://github.com/user-attachments/assets/f55e2ef5-8b34-4794-a609-dfeb59a31b18" />

En este caso, hemos probado a subirle la velocidad y el kp (la constante del PID, P en nuestro caso), y tras algunos fracasos este ensayo ha ido mucho mejor de velocidad y recorrido, pero no nos arriesgaremos con este código, por tanto lo tenemos como segunda alternativa.


## CONCLUSIONES

Después de probar con el mismo código varias veces (más de las que están publicadas), hemos llegado a la conclusión que en ocasiones (la mayoría) el coche funciona perfectamente, hace la vuelta en menos de 20 segundos, 11.5 de media y corrige las desviaciones de la línea por lo que el algoritmo se cumple.  
En otras ocasiones, en las curvas críticas, el coche da media vuelta y trata de seguir la línea por el otro lado o da vueltas tratando de buscarla por lo que pierde tiempo o se queda en bucle.

En conclusión, consideramos que es un algoritmo bueno y que es capaz de funcionar, pero no es 100 % estable, ya que hay veces en las que se bloquea o toma otro camino (en este caso sería resolutivo igualmente ya que está tratando de seguir de alguna otra forma).


