#include <Arduino.h>
#include <DHT.h>




/*
Autores: Felipe e Matheus
última modificação: 12/10/2026 17:40
Dispositivo: Arduino UNO (Controller)
Pendências: 

1 - (OK) Adicionar a conversão da leitura em mm para um valor de nível de água.
2 - Adicionar a leitura da umidade.
3 - Realizar a lógica de encadeamento condicional para ligar o alarme do buzzer e do LED.


*/

/*Variáveis Globais*/

const float height = 1200.0; // em mm
const float offset = 450.0;
const int LimitLevel = 70;
const int LimitHumidity = 90;




/*Dados personalizados*/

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

struct AnalogObject AirHumidity = { 
  {11, 0},  //Trigger = 12 e Echo = 13 
  0
};

DHT dht(AirHumidity.Address[0], DHT11);




/*Protótipos das funções*/
int ScaleWaterLevel(float Value);
float Ultrassonic(struct AnalogObject Sensor);
void Median(struct AnalogObject *Object, int size);
void SensorHumidity(struct AnalogObject *Object);




void setup() {

  Serial.begin(9600);
  pinMode(WaterLevel.Address[0], OUTPUT);
  pinMode(WaterLevel.Address[1], INPUT);
  dht.begin();

}

void loop() {

  Median(&WaterLevel, 5);

  Serial.println("-----------");
  Serial.print(WaterLevel.Value);
  Serial.println("%");
  if (WaterLevel.Value >= LimitLevel){
    Serial.println(AirHumidity.Value);
    
    SensorHumidity(&AirHumidity);
    if (AirHumidity.Value >= LimitHumidity){
      Serial.println("ALERTA!!!!!");
      
    }
  
  }

  // put your main code here, to run repeatedly:
}


//Funções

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

 // Serial.print("Distancia: ");
 // Serial.print(distance_mm);
 // Serial.println(" mm");
  //delay(200);

  return distance_mm;
}

int ScaleWaterLevel(float Distance){
  float auxCalc = height - (Distance - offset);
  float auxCalc2 = (auxCalc * 100)/height; //Encontrar a porcentagem do nível de água.
  if (auxCalc2 < 0.0){
    auxCalc2 = 0.0;
  }

  return ((int)auxCalc2);

}



void Median(struct AnalogObject *Object, int size){

  //Alocação dinâmica com base no tamanho do vetor.
  float *p = (float*)malloc(size*sizeof(float));

  //Leitura da distância
  for (int y = 0; y < size; y++){
    *(p+y) = Ultrassonic(*Object);
    delay(300);
  }
        

  //Ponteiro auxiliar que servirá para ordenar o conjunto de dados inicial.
  float *aux_p = (float*)malloc(size*sizeof(float));
  
  int i = 0;
  int j = 0;

  //Ordena de forma crescente o conjunto de dados com base na quantidade de números maiores
  for (i = 0; i < size; i++) {
    int count = -1; 
    int n_copys = -1;

    for ( j = 0; j < size; j++){

        if (*(p+i) >= *(p+j)){
          count++;
          if (*(p+i) == *(p+j)){
              n_copys++;
          }

        }

    }
    *(aux_p+count) = *(p+i);

    if (n_copys > 0){

      for (int z = 0; z <= n_copys; z++){
        *(aux_p + (count-z)) = *(p+i);
      }
    }
  }

  for (i = 0; i < size; i++ ){
    Serial.println(aux_p[i]);
  }

  Serial.println("-----------");

  float median = 0.0;

  //Cálculo da mediana
  if (size % 2 == 0){

    int medianPos = (size/2) - 1; //posição começa no zero
    median = (aux_p[medianPos] + aux_p[medianPos + 1])/2.0;
    
  }

  else {
    int medianPos = (size/2);
    median = aux_p[medianPos];
  }

  Serial.println(median);
  Serial.println("-----------");

  //Libera a memória alocada
  free(p);
  p = NULL;
  free(aux_p);
  aux_p = NULL;

  Object->Value = ScaleWaterLevel(median); 


}

void SensorHumidity(struct AnalogObject *Object){

  Object->Value = (int)dht.readHumidity();

  //Forçar
  //Object->Value = 80;

}


