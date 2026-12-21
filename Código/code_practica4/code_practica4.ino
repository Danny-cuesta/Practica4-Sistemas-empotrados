//--PRÁCTICA 4 - SISTEMAS EMPOTRADOS

#include "FastLED.h"

//--LEDs
#define PIN_RBGLED 4
#define NUM_LEDS 1  

//--MOTORES
#define PIN_Motor_STBY 3 //--> Enable/Disable motor control
                         //       HIGH: motor control enabled
                         //       LOW: motor control disabled
#define VEL 135 //--> Velocidad de los motores
#define VEL_BUSQUEDA 90 //--> Velocidad del giro cuando pierde la línea (va más lento)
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
#define UMBRAL_NORM 0.41 //--> Umbral normalizado entre 0 y 1

//--SENSOR ULTRASONIDOS
#define TRIG_PIN 13  
#define ECHO_PIN 12 

//--VALOR MEDIO QUE DA CADA SENSOR SOBRE LA LÍNEA
#define BLANCO 75 
#define NEGRO  990 

//--Para controlar el error
float Kp = 90;
float ultimoError = 0; //--> Sirve para saber hacia qué lado se perdió la línea


//--Para medir la distancia
const float V_SOUND_AIR = 0.0343f; // cm/us
float distance = 0.0f;   
long duration  = 0;  

bool comienzo = false; //--> El robot aún no ha empezado a moverse
bool lineaPerdida = false;

String line = "";      //--> Aquí voy juntando las letras que llegan
bool listo = false;   //--> ¿ya me han dicho READY?

bool obstaculo = false; //--> Cambia cuando se detecta un osbtáculo
bool fin = false;

//--Array para almacenar el color de cada LED (aunque solo hay uno)
CRGB leds[NUM_LEDS];

//---------------------------------------------------------------------------------------------------------------------------------


//--Función para normalizar ya que la fórmula de la posición necesita que cada sensor
//  valga 0 cuando ve blanco y 1 cuando ve negro, y analogRead no devuelve eso
float normalize(int lectura) {
  float v = (float)(lectura - BLANCO) / (NEGRO - BLANCO); //--> "Movemos" el origen donde el blanco pasa a ser 0 y el negro 1
  return constrain(v, 0.0, 1.0); //--> LIMITA A v AL RANGO ENTRE 0 Y 1
}


//--Función general para mover el coche
void mover(int velIzq, int velDer){
  //--Right Side
  if (velDer >= 0) {
    digitalWrite(PIN_Motor_AIN_1, HIGH); //--> Mueve la rueda derecha hacia delante
  }
  else {
    digitalWrite(PIN_Motor_AIN_1, LOW); //--> Hacia atrás
  } 
  analogWrite(PIN_Motor_PWMA, abs(velDer)); //--> Sirve para controlar cuánta velocidad aplica el motor (lo mismo para la izquierda)

  //--Left Side
  if (velIzq >= 0) {
    digitalWrite(PIN_Motor_BIN_1, HIGH); //--> Mueve la rueda izquierda hacia delante
  }
  else {
    digitalWrite(PIN_Motor_BIN_1, LOW); //--> Hacia atrás
  } 
  analogWrite(PIN_Motor_PWMB, abs(velIzq));

}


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

  //--Inicializamos el led y ajustamos el brillo
  FastLED.addLeds<NEOPIXEL, PIN_RBGLED>(leds, NUM_LEDS);
  FastLED.setBrightness(20);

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
  duration = pulseIn(ECHO_PIN, HIGH, 6000); //--> Máximo 6 ms de espera
  if (duration == 0){
    distance = 999;
  }
  else{
    distance = (duration * V_SOUND_AIR) / 2.0f; //--> Solo si llega la señal calculamos la distancia
  }


  //--Enable, activa los motores
  digitalWrite(PIN_Motor_STBY, HIGH);


  if (comienzo == false){
    Serial.println("START_LAP"); //--> Inicio de la vuelta
    comienzo = true;

  }
  
  //--Infrarrojos
  float izq = normalize(analogRead(PIN_ITR20001_LEFT));
  float cen = normalize(analogRead(PIN_ITR20001_MIDDLE));
  float der = normalize(analogRead(PIN_ITR20001_RIGHT));


  //--PARA CORREGIR DESVIACIÓN (Aplicamos el P de un PID)

  //--Media ponderada para calcular el punto en el que está concentrado el negro
  float suma = izq + cen + der;
  float posicion = 0;

  //bool hayLinea = izqNegro || cenNegro || derNegro;
  bool hayLinea = suma > 0.3; //--> Si la linea entre todos los sensores suman algo de negro

  if (hayLinea){
    posicion = (-1.0 * izq + 0.0 * cen + 1.0 * der) / suma; //--> Solo se calcula si hay línea
  }

  //--Definimos el error que dice cuánto se desvía de la línea del centro
  float error = posicion; //--> Se calcula en cada vuelta
  float correccion = Kp * error;

  //--APLICAMOS LA CORRECCIÓN DE LA DESVIACIÓN pero entre el rango de -255 a 255 porque es lo que admite analogWrite
  //  (Ponemos -255 en vez de 0 para que admita los valores negativos, para la velocidad hacia la izquierda)
  int izqCorregida = constrain(VEL + correccion, -255, 255); 
  int derCorregida = constrain(VEL - correccion, -255, 255);


  //--Si no ha llegado al final, gestionar todo el funcionamiento
  if(fin == false){

    if (hayLinea) {
      lineaPerdida = false; //--> Detecta la línea
      leds[0] = CRGB(0, 255, 0);   //--> Verde
      FastLED.show(); //--> Enciende el led
    }
    else if (!lineaPerdida) {    //--> La pierde
      leds[0] = CRGB(255, 0, 0);   //--> Rojo
      FastLED.show();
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

      //--Fin del circuito
      Serial.println("END_LAP");
      fin = true; 
    }


    //--Si no detecta algún obstáculo, mover el coche en función de la curva de la línea
    if(obstaculo == false){ //--> Si hay un obstaculo delante dejamos de comprobar si hay linea

      if (hayLinea) { //--> Si detecta la línea, se aplica directamente la corrección del giro
        mover(izqCorregida, derCorregida);

        ultimoError = error; //--> Actualizar ultimo error (lo guardamos por si perdemos la línea)
      }

      //--NO HAY LINEA
      else{
        if (ultimoError > 0){ //--> El ultimo error indica que giró a la derecha, buscar la línea por ahí
          mover(VEL_BUSQUEDA, -VEL_BUSQUEDA); //--> Gira a la derecha
        }
        else{
          mover(-VEL_BUSQUEDA, VEL_BUSQUEDA); //--> Girar a la izquierda
        }
      }
    }

  }

}

