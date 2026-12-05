#include <Arduino.h>
#include <DHT.h>




/*
Autores: Felipe e Matheus
última modificação: 04/12/2026 17:40
Dispositivo: Arduino UNO (Controller)
Pendências: 

1 - (OK) Adicionar a conversão da leitura em mm para um valor de nível de água.
2 - (OK) Adicionar a leitura da umidade.
3 - Realizar a lógica de encadeamento condicional para ligar o alarme do buzzer e do LED.


*/

/*Variáveis Globais*/

const float height = 190.0; // em mm
const float offset = (350); //450mm no mínimo por causa do range do sensor
const int LimitLevel = 70;
const int LimitHumidity = 30; //Ideal é 90, mas para teste deixar um valor baixo.




/*Dados personalizados*/

struct AnalogObject{
  const byte Address[2];
  int Value;
};

  
struct DigitalObject {
  const byte Address;
  const bool Type; // 0 para LED e 1 para Buzzer (passivo) e se for um buzzer ativo use 0.
  bool OutputValue;

};



/*Declaração do Objeto de leitura do nível da água*/

struct AnalogObject WaterLevel = { 
  {12, 13},  //Trigger = 12 e Echo = 13 
  0
};


/*Declaração do Objeto de leitura da umidade do ar*/
struct AnalogObject AirHumidity = { 
  {11, 0},  //Trigger = 12 e Echo = 13 
  0
};

DHT dht(AirHumidity.Address[0], DHT11);


struct DigitalObject Buzzer = {
  6,
  true,
  false,
};

struct DigitalObject Led = {
  7,
  false,
  false
};


/*Protótipos das funções*/
int ScaleWaterLevel(float Value);
float Ultrassonic(struct AnalogObject Sensor);
void Median(struct AnalogObject *Object, int size);
void SensorHumidity(struct AnalogObject *Object);
void Alert(struct DigitalObject *Object);




void setup() {

  Serial.begin(9600);
  pinMode(WaterLevel.Address[0], OUTPUT);
  pinMode(WaterLevel.Address[1], INPUT);
  pinMode(Led.Address, OUTPUT);
  pinMode(Buzzer.Address, OUTPUT);
  dht.begin();

}

void loop() {

  Median(&WaterLevel, 5);

  Serial.println("-----------");
  Serial.print("Nível da Água: ");
  Serial.print(WaterLevel.Value);
  Serial.println("%");
  if (WaterLevel.Value >= LimitLevel){
    SensorHumidity(&AirHumidity);

    Serial.print("Umidade do ar: ");
    Serial.print(AirHumidity.Value);
    Serial.println("%");
    if (AirHumidity.Value >= LimitHumidity){
      Serial.println("ALERTA!!!!!");
      Alert(&Led);
      Alert(&Buzzer);
      
    }
    else {
      digitalWrite(Led.Address, LOW);
      noTone(Buzzer.Address);
    }

  
  }
  else {
    digitalWrite(Led.Address, LOW);
    noTone(Buzzer.Address);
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
  Serial.println(Distance);
  float auxCalc = height - (Distance - offset);
  float auxCalc2 = (auxCalc * 100)/height; //Encontrar a porcentagem do nível de água.
  if (auxCalc2 < 0.0){
    auxCalc2 = 0.0;
  }

  return ((int)auxCalc2);

}

void Alert(struct DigitalObject *Object){

  if (Object->Type){
    //Saída do tipo buzzer passivo
    if (Object->OutputValue == false){
      tone(Object->Address, 1000);
      Object->OutputValue = true;
    }
    else {
      noTone(Object->Address);
      Object->OutputValue = false;
    }

  }
  else {
    if (Object->OutputValue == false){
      digitalWrite(Object->Address, HIGH);
      Object->OutputValue = true;
    }
    else {
      digitalWrite(Object->Address, LOW);
      Object->OutputValue = false;
    }
  }

  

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

  /* - - - Monitoramento da mediana pelo monitor serial

  for (i = 0; i < size; i++ ){
    Serial.println(aux_p[i]);
  }
    
  Serial.println("-----------");
  */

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

  /*
  Serial.println(median);
  Serial.println("-----------");
  */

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


