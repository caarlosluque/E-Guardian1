#include <Arduino.h>
#include <NewPing.h>
#include <HCSR04.h>

// put function declarations here:
int myFunction(int, int);
int valorSensor;


//Pines del sensor ultrasonido
const int PIN_Trigger_Sensor = 4;
const int PIN_Echo_Sensor = 5;
//////////////////////////////
//Pines del motor de vibracion
const int PIN_Motor_Vibracion = 18;
//////////////////////////////
bool objetoCercano = true;
bool objetoAnterior = true;
//Timer hardware
hw_timer_t * timer = NULL;
uint64_t tiempoReg;
//////////////////////////////
float distancia=0;

void activarPulso(int pin, unsigned long duracion) {

  digitalWrite(pin, LOW);
  delayMicroseconds(2);
  digitalWrite(pin, HIGH);
  delayMicroseconds(duracion);
  digitalWrite(pin, LOW);
}

//Interrupcion externa del pin Echo
/*void IRAM_ATTR detectaEcho(){

  timerStop(timer);
  tiempoReg = timerRead(timer);//microsegundos
  //Distance = (ECHO high level time X ultrasonic velocity (Speed of Sound in air 340m/sec) / 2
  distancia = (tiempoReg * 0.000001) * 340 / 2;
}*/

bool waitForPin(int pin, int estado, unsigned long timeoutUs){
  unsigned long inicio = micros();
  while (digitalRead(pin) != estado) {
    if (micros() - inicio > timeoutUs) {
      return false;
    }
  }
  return true;
}

float calculaDistancia(uint64_t tiempoMicrosegundos){
  return (tiempoMicrosegundos * 0.000001) * 340 / 2;
}

long pulsoVuelta(){

  activarPulso(PIN_Trigger_Sensor, 10);
  //empiezo time hardware
  timerRestart(timer);
  timerStart(timer);
  
  if (!waitForPin(PIN_Echo_Sensor, HIGH, 25000)) {
    return 0;
  }

  timerWrite(timer, 0);
  timerStart(timer);

  // Esperar a que Echo baje
  while (digitalRead(PIN_Echo_Sensor) == HIGH) {
    // espera activa
  }

  timerStop(timer);

  tiempoReg = timerRead(timer);
  
  

  return tiempoReg;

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

  //attachInterrupt(digitalPinToInterrupt(PIN_Echo_Sensor), detectaEcho, CHANGE);
  

}

void loop() {
  // put your main code here, to run repeatedly:

  //Espero a que el pin Echo se ponga en HIGH
  
  //Registrar tiempo
  //Calcular distancia
  long tiempo;
  tiempo = pulsoVuelta();
  distancia = calculaDistancia(tiempo);
  // Serial.println("Distancia: ");
  Serial.println(distancia);

  if (distancia != 0){
    
    digitalWrite(PIN_Motor_Vibracion, HIGH);
    objetoCercano = true;
    
    
  } else {
    digitalWrite(PIN_Motor_Vibracion, LOW);
    objetoCercano = false;
    
  }
  
  /*if(objetoCercano && !objetoAnterior){
      Serial.println("Objeto cercano");
      objetoAnterior = true;
    } else if (!objetoCercano && objetoAnterior){
      Serial.println("Objeto no detectado");
      objetoAnterior = false;
    }
*/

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