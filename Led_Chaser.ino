#include <Arduino.h> 
const byte interruptPin = 2;
int pins[5] = {3,5,6,9,11};
volatile byte direction = HIGH;

void changeDirection();

void setup() {
    for(int i = 0; i<5; i++){
      pinMode(pins[i],OUTPUT);
    }
  pinMode(interruptPin, INPUT_PULLUP);
  pinMode(A0,INPUT);
  pinMode(A1,INPUT);
  attachInterrupt(digitalPinToInterrupt(interruptPin), changeDirection, CHANGE);

}

void loop() {
  int d = analogRead(A0) + 100;
  int b = analogRead(A1);
  
  if(direction) {
    for(int i=0; i<5; i++)
    {
  	analogWrite(pins[i], b);
    delay(d);
    digitalWrite(pins[i], LOW);    
    }
  }
  else {
   	for(int i=4; i>=0; i--)
    {
  	analogWrite(pins[i], b);
    delay(d);
    digitalWrite(pins[i], LOW);    
    }
  }
}

void changeDirection(){
  direction = !direction;
}