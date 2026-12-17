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
#define VEL 50 //--> Velocidad de los motores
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

bool comienzo = true; //--> Empieza directamente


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
  


}


//---------------------------------------------------------------------------------------------------------------------------------


//--FUNCIÓN BUCLE
void loop() {


  digitalWrite(PIN_Motor_STBY, HIGH); //--> Enable, activa los motores

  if (comienzo == true){
    Serial.println("START_LAP"); //--> Inicio de la vuelta
    comienzo = false;

  }
  
  //--Infrarrojos
  int izq = analogRead(PIN_ITR20001_LEFT);
  int cen = analogRead(PIN_ITR20001_MIDDLE);
  int der = analogRead(PIN_ITR20001_RIGHT);

  Serial.print("Izq: ");  Serial.print(izq);
  Serial.print("  Cen: "); Serial.print(cen);
  Serial.print("  Der: "); Serial.println(der);

  delay(200);

  //--Variables de condición para detectar la línea negra (que supere el umbral)
  bool izqNegro = izq > UMBRAL_INFRARROJO;
  bool cenNegro = cen > UMBRAL_INFRARROJO;
  bool derNegro = der > UMBRAL_INFRARROJO;

  //--Hacer condiciones a partir de aquí para que si detecta la línea se mueva

  //--GIRO IZQUIERDA
  if (izqNegro == true){
    //--Right Side
    digitalWrite(PIN_Motor_AIN_1, HIGH);
    analogWrite(PIN_Motor_PWMA, VEL);
    //--Left Side
    digitalWrite(PIN_Motor_BIN_1, LOW);
    analogWrite(PIN_Motor_PWMB, 0);
  }

  //--RECTO
  else if (cenNegro == true){
    //--Right Side
    digitalWrite(PIN_Motor_AIN_1, HIGH);
    analogWrite(PIN_Motor_PWMA, VEL);
    //--Left Side
    digitalWrite(PIN_Motor_BIN_1, HIGH);
    analogWrite(PIN_Motor_PWMB, VEL);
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
    Serial.println("LINE_LOST"); 

    //--Right Side
    digitalWrite(PIN_Motor_AIN_1, LOW);
    analogWrite(PIN_Motor_PWMA, 0);
    //--Left Side
    digitalWrite(PIN_Motor_BIN_1, LOW);
    analogWrite(PIN_Motor_PWMB, 0);
  }


}


