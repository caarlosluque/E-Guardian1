#include <Arduino.h>
#include <NewPing.h>

// put function declarations here:
int myFunction(int, int);
int valorSensor;
//Pines del sensor ultrasonido
const int PIN_Trigger_Sensor = 4;
const int PIN_Echo_Sensor = 5;
//////////////////////////////
//Pines del motor de vibracion
const int PIN_Motor_Vibracion = 1;
//////////////////////////////
//Timer hardware
hw_timer_t * timer = NULL;
uint64_t tiempoReg;
//////////////////////////////
float distancia=0;

void activarPulso(int pin, unsigned long duracion) {
  static unsigned long tiempoInicio = 0;
  static bool activo = false;

  // Si no está activo, lo encendemos y guardamos la hora
  if (!activo) {
    digitalWrite(pin, HIGH);
    tiempoInicio = micros();
    activo = true;
  }

  // Si ya pasó el tiempo, lo apagamos y reseteamos
  if (activo && (micros() - tiempoInicio >= duracion)) {
    digitalWrite(pin, LOW);
    activo = false;
  }
}

//Interrupcion externa del pin Echo
void IRAM_ATTR detectaEcho(){

  timerStop(timer);
  tiempoReg = timerRead(timer);//microsegundos

  //Distance = (ECHO high level time X ultrasonic velocity (Speed of Sound in air 340m/sec) / 2
  distancia = (tiempoReg * 0.000001) * 340 / 2;

}


void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);

  //Inicializo el timer
  timer = timerBegin(0, 80, true);
  timerWrite(timer, 0);

  //Inicializar sensor ultrasonido
  pinMode(PIN_Trigger_Sensor,OUTPUT);
  pinMode(PIN_Echo_Sensor, OUTPUT);

  digitalWrite(PIN_Trigger_Sensor, LOW);
  digitalWrite(PIN_Echo_Sensor, LOW);

  pinMode(PIN_Echo_Sensor, INPUT);
  /////////////////////////////////////

  //Pin del motor de vibracion
  //pinMode(PIN_Motor_Vibracion, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(PIN_Echo_Sensor), detectaEcho, CHANGE);

}

void loop() {
  // put your main code here, to run repeatedly:
  activarPulso(PIN_Trigger_Sensor, 10);
  //empiezo time hardware
  timerRestart(timer);
  timerStart(timer);
  tiempoReg=0;
  //cuando echo devuelva pulso -> se para timer
  //se calcula distancia con la duracion de timer

  Serial.println(distancia);

  //Testeo motor
  /*digitalWrite(5, HIGH);
  delay(2000);

  digitalWrite(5, LOW);
  delay(2000);*/
  ////////////////////////////////////////////



}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}