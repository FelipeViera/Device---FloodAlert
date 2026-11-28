#include <Arduino.h>


struct AnalogObject{
  const byte Address[2];
  int Value;
};

struct DigitalObject {
  const byte Address;
  bool Value;
};

/*Declaração do Objeto de leitura do nível da água*/

struct AnalogObject WaterLevel = { 
  {12, 13},  //Trigger = 12 e Echo = 13 
  0
};

float Ultrassonic(struct AnalogObject Sensor);



void setup() {

  Serial.begin(9600);
  pinMode(WaterLevel.Address[0], OUTPUT);
  pinMode(WaterLevel.Address[1], INPUT);

}

void loop() {

  Ultrassonic(WaterLevel);
  // put your main code here, to run repeatedly:
}

float Ultrassonic(struct AnalogObject Sensor){

  // Garante pulso limpo e envia disparo de 10 microssegundos
  digitalWrite(Sensor.Address[0], LOW);
  delayMicroseconds(2);
  digitalWrite(Sensor.Address[0], HIGH);
  delayMicroseconds(10);
  digitalWrite(Sensor.Address[0], LOW);

  // Mede o tempo do pulso de retorno em microssegundos
  long pulsoreturn = pulseIn(Sensor.Address[1], HIGH);

  // Velocidade do som ~0,343 mm/us -> ida e volta, por isso o 2
  float distance_mm = (pulsoreturn * 0.343) / 2.0;

  Serial.print("Distancia: ");
  Serial.print(distance_mm);
  Serial.println(" mm");
  delay(200);

  return distance_mm;
}


