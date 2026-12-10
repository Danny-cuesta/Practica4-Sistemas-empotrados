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

## VIDEOS DEL FUNCIONAMIENTO

// Sensor Infra-rojo
#define PIN_ITR20001_LEFT   A2
#define PIN_ITR20001_MIDDLE A1
#define PIN_ITR20001_RIGHT  A0

// Enable/Disable motor control.
//  HIGH: motor control enabled
//  LOW: motor control disabled
#define PIN_Motor_STBY 3

// Group A Motors (Right Side)
// PIN_Motor_AIN_1: Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_AIN_1 7
// PIN_Motor_PWMA: Analog output [0-255]. It provides speed.
#define PIN_Motor_PWMA 5

// Group B Motors (Left Side)
// PIN_Motor_BIN_1: Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_BIN_1 8
// PIN_Motor_PWMB: Analog output [0-255]. It provides speed.
#define PIN_Motor_PWMB 6

void setup() {
  Serial.begin(9600);   // para ver los valores en el ordenador
  // put your setup code here, to run once:
  pinMode(PIN_Motor_STBY, OUTPUT);
  pinMode(PIN_Motor_AIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMA, OUTPUT);
  pinMode(PIN_Motor_BIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMB, OUTPUT);
  

}

void loop() {
  // put your main code here, to run repeatedly:

  //digitalWrite(PIN_Motor_STBY, HIGH);

  //digitalWrite(PIN_Motor_AIN_1, HIGH);
  //digitalWrite(PIN_Motor_PWMA, HIGH);

  //digitalWrite(PIN_Motor_BIN_1, HIGH);
  //digitalWrite(PIN_Motor_PWMB, HIGH);

  int izq = analogRead(PIN_ITR20001_LEFT);
  int cen = analogRead(PIN_ITR20001_MIDDLE);
  int der = analogRead(PIN_ITR20001_RIGHT);

  Serial.print("Izq: ");  Serial.print(izq);
  Serial.print("  Cen: "); Serial.print(cen);
  Serial.print("  Der: "); Serial.println(der);

  delay(200);

}
