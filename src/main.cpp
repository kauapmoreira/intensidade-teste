#include <Arduino.h>
#include <DHT.h>

// pinos e configuração do dht
const int pinLedVermelho = 4;
const int pinLedAzul = 2;

#define pinDHT 5
#define tipoDHT DHT22

// limite das temperaturas
const float temp_limite = 30.0;
const float temp_max = 45.0;

const float umid_limite = 70.0;
const float umid_max = 90.0;

// variaveis
float tempC_anterior = 0.0;
float umidade_anterior = 0.0;

DHT medidor(pinDHT, tipoDHT);

unsigned long tempoAnterior = 0;
const unsigned long intervalo = 2000;

void setup()
{
  Serial.begin(115200);
  medidor.begin();

  pinMode(pinLedVermelho, OUTPUT);
  pinMode(pinLedAzul, OUTPUT);

  analogWrite(pinLedVermelho, 0);
  analogWrite(pinLedAzul, 0);
}

void loop()
{
  unsigned long tempoAtual = millis();

  if (tempoAtual - tempoAnterior >= intervalo)
  {
    tempoAnterior = tempoAtual;

    float tempC = medidor.readTemperature();
    float tempF = medidor.readTemperature(true);
    float umidade = medidor.readHumidity();

    // serial monitor
    if (tempC != tempC_anterior || umidade != umidade_anterior)
    {
      Serial.print("temp em C: ");
      Serial.println(tempC);
      Serial.print("temp em F: ");
      Serial.println(tempF);
      Serial.print("umidade: ");
      Serial.println(umidade);
      Serial.println("----------------");

      tempC_anterior = tempC;
      umidade_anterior = umidade;
    }

    // controle da temperatura
    int brilhoVermelho = 0;
    if (tempC > 23)
    {
      brilhoVermelho = 0; // Desligado
    }
    else if (tempC < 22)
    {
      brilhoVermelho = 64; //(~25%)
    }
    else if (tempC < 24)
    {
      brilhoVermelho = 128; //(~50%)
    }
    else if (tempC < 26)
    {
      brilhoVermelho = 192; //(~75%)
    }
    else
    {
      brilhoVermelho = 255; // (100%)
    }
    analogWrite(pinLedVermelho, brilhoVermelho);
    // controle da umidade
    int brilhoAzul = 0;
    if (umidade > 70)
    {
      brilhoAzul = 0; // Desligado
    }
    else if (umidade < 75.0)
    {
      brilhoAzul = 64; //(~25%)
    }
    else if (umidade < 80.0)
    {
      brilhoAzul = 128; //(~50%)
    }
    else if (umidade < 85.0)
    {
      brilhoAzul = 192; //(~75%)
    }
    else
    {
      brilhoAzul = 255; //(100%)
    }
    analogWrite(pinLedAzul, brilhoAzul);
  }
}