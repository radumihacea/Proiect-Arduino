#include <DHT11.h>
#define DHT11PIN 4


const int LEDPIN = 13;
const int RELAYPIN = 6;
DHT11 dht11(DHT11PIN);
int temp;
const int tempMax = 30;
const int tempMin = 20;
const int REDPIN=A3;
const int GREENPIN=A1;
const int BLUEPIN=A1;


void ledFull(){
  digitalWrite(REDPIN,255);
  digitalWrite(GREENPIN,255);
  digitalWrite(BLUEPIN,255);
}


void ledBlue(){
  digitalWrite(REDPIN,0);
  digitalWrite(GREENPIN,0);
  digitalWrite(BLUEPIN,220);
}

void ledRed(){
  digitalWrite(REDPIN,255);
  digitalWrite(GREENPIN,0);
  digitalWrite(BLUEPIN,0);
}

void ledGreen(){
  digitalWrite(REDPIN,20);
  digitalWrite(GREENPIN,240);
  digitalWrite(BLUEPIN,15);
}

void setup() {
  Serial.begin(9600);
  pinMode(LEDPIN,OUTPUT);
  pinMode(RELAYPIN,OUTPUT);
  pinMode(REDPIN,OUTPUT);
  pinMode(GREENPIN,OUTPUT);
  pinMode(BLUEPIN,OUTPUT);
  digitalWrite(LEDPIN,HIGH);
}



void loop() {
  temp = dht11.readTemperature();
  Serial.print("Temperatura:");
  Serial.println(temp);

  if (temp>=tempMax) {
    digitalWrite(RELAYPIN,LOW);
    Serial.println("Ventilator pornit");
    ledGreen();
  }
  else 
  {
    if (temp<tempMin) ledBlue();
    else{
      ledRed();
      digitalWrite(RELAYPIN,HIGH);
      Serial.println("Ventilator oprit");
  }
  }
  
  delay(1000);
  digitalWrite(LEDPIN,LOW);
  delay(1000);
}
