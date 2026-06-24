#include <Arduino.h>
#include <NewPing.h>
#include <HCSR04.h>

// put function declarations here:
int myFunction(int, int);
int valorSensor;


//Pines del sensor ultrasonido
const int PIN_Trigger_Sensor = 12;
const int PIN_Echo_Sensor = 14;
const int PIN_Motor = 13;

const int PIN_Trigger_Sensor2 = 4;
const int PIN_Echo_Sensor2 = 5;
//////////////////////////////
//Pines del motor de vibracion
//const int PIN_Motor_Vibracion = 18;
//////////////////////////////
bool objetoCercano = true;
bool objetoAnterior = true;
//Timer hardware
hw_timer_t * timer = NULL;
uint64_t tiempoReg;
//////////////////////////////
float distancia=0;
float distancia2=0;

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

long pulsoVuelta(int PIN_Trigger, int PIN_Echo) {

  activarPulso(PIN_Trigger, 10);
  //empiezo time hardware
  timerRestart(timer);
  timerStart(timer);
  
  if (!waitForPin(PIN_Echo, HIGH, 25000)) {
    return 0;
  }

  timerWrite(timer, 0);
  timerStart(timer);

  // Esperar a que Echo baje
  while (digitalRead(PIN_Echo) == HIGH) {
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
  pinMode(PIN_Trigger_Sensor2,OUTPUT);
  pinMode(PIN_Echo_Sensor2, OUTPUT);
  pinMode(PIN_Motor, OUTPUT);

  digitalWrite(PIN_Trigger_Sensor, LOW);
  digitalWrite(PIN_Echo_Sensor, LOW);
  digitalWrite(PIN_Trigger_Sensor2, LOW);
  digitalWrite(PIN_Echo_Sensor2, LOW);

  pinMode(PIN_Echo_Sensor, INPUT);
  pinMode(PIN_Echo_Sensor2, INPUT);

}

void loop() {

  long tiempo;
  long tiempo2;
  tiempo = pulsoVuelta(PIN_Trigger_Sensor, PIN_Echo_Sensor);
  tiempo2 = pulsoVuelta(PIN_Trigger_Sensor2, PIN_Echo_Sensor2);
  distancia = calculaDistancia(tiempo);
  distancia2 = calculaDistancia(tiempo2);
  Serial.println(distancia);
  Serial.println(distancia2);
  if (distancia < 1 || distancia2 < 1) {
    
    objetoCercano = true;
    
    
  } else {
    objetoCercano = false;
    digitalWrite(PIN_Motor, LOW);
  }
  
  if(objetoCercano && !objetoAnterior){
      Serial.println("Objeto cercano");
      //digitalWrite(PIN_Motor, HIGH);
      digitalWrite(PIN_Motor, HIGH);
      objetoAnterior = true;
    } else if (!objetoCercano && objetoAnterior){
      Serial.println("Objeto no detectado");
      //digitalWrite(PIN_Motor, LOW);
      digitalWrite(PIN_Motor, LOW);
      objetoAnterior = false;
    }


  //Testeo motor
  // digitalWrite(PIN_Motor, HIGH);
  // delay(2000);

  // digitalWrite(PIN_Motor, LOW);
  // delay(2000);
  ////////////////////////////////////////////

  delay(60);

}

