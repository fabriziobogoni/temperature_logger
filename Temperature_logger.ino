
//include per DHT11
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
//include per termocoppia
#include "max6675.h"


//define per DHT11
#define DHTPIN 7     // Digital pin connected to the DHT sensor 
#define DHTTYPE    DHT11     // DHT 11

//define per termocouple
#define  thermoDO  6
#define  thermoCS  5
#define  thermoCLK 4
#define  vccPin    3
#define  gndPin    2

float Vout = 0;
float Rt;
float T_NTC;
float T_DHT11 = 0;
float T_TERMO = 0;


const float R25 = 10000.00;
const float Vi = 1023.00;

const float T0 = 273.15;
const float T2 = 298.15;
const float B = 3965;

unsigned long now;
unsigned long oldTime;
const long TimeToRead = 2000;


//inizializza oggetto DHT11
DHT dht(DHTPIN, DHTTYPE);

//inizializza oggetto thermocouple 
MAX6675 thermocouple(thermoCLK, thermoCS, thermoDO);


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  oldTime = millis();

  //inizializza oggetto dht
  
  dht.begin();
  //alimenta twermocouple
  pinMode(vccPin, OUTPUT);
  pinMode(gndPin, OUTPUT);      

  digitalWrite(vccPin, HIGH);
  digitalWrite(gndPin, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:

  now = millis();
  if(now >= oldTime + TimeToRead){
  
    
    oldTime = now;
    //lettura NTC
    Vout = analogRead(A0);                    //leggo il valore di Vout
    Rt = (Vi/Vout - 1)*R25;                    //Ricavo il Valore di Rt
    T_NTC =  (B/(log(Rt/R25) + (B/T2))) - T0;    //Conoscendo Rt ricavo il valore Di T1
    //fine lettura NTC

    //lettura DHT11
    T_DHT11 = dht.readTemperature();
    
    //fine lettura DHT11

    //lettura termocouple
    T_TERMO = thermocouple.readCelsius();
    //fine lettura     //lettura termocouple

    
    //Creo dato in per file csv e lo invio su seriale
    Serial.print(millis());
    Serial.print(",");
    Serial.print(T_NTC);
    Serial.print(",");
    Serial.print(T_DHT11);
    Serial.print(",");
    Serial.print(T_TERMO);
    Serial.println("");
    

    
  }
 

}
