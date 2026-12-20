//--PRÁCTICA 4 - SISTEMAS EMPOTRADOS

#include "FastLED.h"
#include <PubSubClient.h>


//--LEDs
#define PIN_RBGLED 4
#define NUM_LEDS 1  

//--MOTORES
#define PIN_Motor_STBY 3 //--> Enable/Disable motor control
                         //       HIGH: motor control enabled
                         //       LOW: motor control disabled
#define VEL 60 //--> Velocidad de los motores
// Group A Motors (Right Side)
#define PIN_Motor_AIN_1 7 //--> Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_PWMA 5 //--> Analog output [0-255]. It provides speed
// Group B Motors (Left Side)
#define PIN_Motor_BIN_1 8 //--> Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_PWMB 6 //--> Analog output [0-255]. It provides speed
//--> RECORDEMOS QUE LOS PINES QUE PUEDEN USAR EL analogWrite SON LOS DEL PWM !!! 

//--SENSOR INFRARROJO
#define PIN_ITR20001_LEFT   A2
#define PIN_ITR20001_MIDDLE A1  
#define PIN_ITR20001_RIGHT  A0
#define UMBRAL_INFRARROJO 450 //--> Límite definido por nosotras para que detecte la línea

//--SENSOR ULTRASONIDOS
#define TRIG_PIN 13  
#define ECHO_PIN 12 

//--Para medir la distancia
const float V_SOUND_AIR = 0.0343f; // cm/us
float distance = 0.0f;   
long duration  = 0;  

bool comienzo = false; //--> El robot aún no ha empezado a moverse
bool lineaPerdida = false;   // variable global

String line = "";      // aquí voy juntando las letras que llegan
bool listo = false;   // ¿ya me han dicho READY?

bool obstaculo = false; // cambia cuando se detecta un osbtáculo
bool fin = false;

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

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  digitalWrite(TRIG_PIN, LOW);

  //--Bucle para detectar cuando se ejecuta el esp32 y que se pueda imprimir el mensaje de inicio
  while (!listo) {                     
    if (Serial.available()) { 
      char c = Serial.read(); 

      if (c == '\n') { // ¿es el salto de línea? → fin de la palabra
        line.trim(); // limpio espacios y el '\r'
        if (line == "READY") listo = true;// ¿la palabra es READY? → salgo del bucle
        line = ""; // vacío para empezar de cero
      } else {
        line += c; // si no es salto de línea, añado la letra
      }
    }
}

}


//---------------------------------------------------------------------------------------------------------------------------------


//--FUNCIÓN BUCLE
void loop() {

  //--Generamos pulsos en el disparador
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  //--Leer el pulso de duración y la distancia
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = (duration * V_SOUND_AIR) / 2.0f; 
  digitalWrite(PIN_Motor_STBY, HIGH); //--> Enable, activa los motores

  if (comienzo == false){
    Serial.println("START_LAP"); //--> Inicio de la vuelta
    comienzo = true;

  }
  
  //--Infrarrojos
  int izq = analogRead(PIN_ITR20001_LEFT);
  int cen = analogRead(PIN_ITR20001_MIDDLE);
  int der = analogRead(PIN_ITR20001_RIGHT);

  //--Variables de condición para detectar la línea negra (que supere el umbral)
  bool izqNegro = izq > UMBRAL_INFRARROJO;
  bool cenNegro = cen > UMBRAL_INFRARROJO;
  bool derNegro = der > UMBRAL_INFRARROJO;

  bool hayLinea = izqNegro || cenNegro || derNegro;

  

  Serial.print("Distance: ");
  Serial.print(distance, 2);//--> Muestra 2 decimales para mayor exactitud
  Serial.println(" cm");

  if(fin == false){

    if (hayLinea) {
      lineaPerdida = false; //--> Detecta la línea
    }
    else if (!lineaPerdida) {    //--> La pierde
      Serial.println("LINE_LOST");
      lineaPerdida = true;
    }

    //--Si detecta un obstáculo, se para
    if(distance < 8){
      obstaculo = true;
      Serial.print("OBSTACLE_DETECTED:");
      Serial.println(distance);
      //--Right Side
      digitalWrite(PIN_Motor_AIN_1, LOW);
      analogWrite(PIN_Motor_PWMA, 0);
      //--Left Side
      digitalWrite(PIN_Motor_BIN_1, LOW);
      analogWrite(PIN_Motor_PWMB, 0);    

      // Fin del circuito
      Serial.println("END_LAP");
      fin = true; 
    }
    
    //--Condiciones para que si detecta la línea se mueva

    if(obstaculo == false){ // Si hay un obstaculo delante dejamos de comprobar si hay linea

      //--GIRO IZQUIERDA
      if (cenNegro == true){
        //--Right Side
        digitalWrite(PIN_Motor_AIN_1, HIGH);
        analogWrite(PIN_Motor_PWMA, VEL);
        //--Left Side
        digitalWrite(PIN_Motor_BIN_1, HIGH);
        analogWrite(PIN_Motor_PWMB, VEL);
      }

      //--RECTO
      else if (izqNegro == true){
        //--Right Side
        digitalWrite(PIN_Motor_AIN_1, HIGH);
        analogWrite(PIN_Motor_PWMA, VEL);
        //--Left Side
        digitalWrite(PIN_Motor_BIN_1, LOW);
        analogWrite(PIN_Motor_PWMB, 0);
      }

      //--GIRO DERECHA
      else if (derNegro == true){
        //--Right Side
        digitalWrite(PIN_Motor_AIN_1, LOW);
        analogWrite(PIN_Motor_PWMA, 0);
        //--Left Side
        digitalWrite(PIN_Motor_BIN_1, HIGH);
        analogWrite(PIN_Motor_PWMB, VEL);
      }

      //--NO HAY LINEA
      else{
        //Serial.println("LINE_LOST"); 

        //--Right Side
        digitalWrite(PIN_Motor_AIN_1, LOW);
        analogWrite(PIN_Motor_PWMA, 0);
        //--Left Side
        digitalWrite(PIN_Motor_BIN_1, LOW);
        analogWrite(PIN_Motor_PWMB, 0);
      }

    }
  }

}

