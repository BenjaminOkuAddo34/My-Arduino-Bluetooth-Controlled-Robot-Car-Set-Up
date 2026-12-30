/* Arduino Uno 4WD RC car example
   L298N: ENA=5 IN1=7 IN2=8; ENB=6 IN3=9 IN4=10
   HC-05: Arduino RX=2 TX=3 (use a voltage divider on HC-05 RX)
   HC-SR04: TRIG=11 ECHO=12
   Commands from Bluetooth terminal: F B L R S
*/
#include <SoftwareSerial.h>
SoftwareSerial bluetooth(2, 3);
const byte ENA=5, IN1=7, IN2=8, ENB=6, IN3=9, IN4=10;
const byte TRIG=11, ECHO=12;
int motorSpeed=170;
bool forward=false;
void setSide(byte en, byte a, byte b, int dir){
  digitalWrite(a, dir>0); digitalWrite(b, dir<0);
  analogWrite(en, dir==0 ? 0 : motorSpeed);
}
void drive(int left, int right){setSide(ENA,IN1,IN2,left);setSide(ENB,IN3,IN4,right);}
void stopCar(){drive(0,0);}
long distanceCm(){
  digitalWrite(TRIG,LOW); delayMicroseconds(3); digitalWrite(TRIG,HIGH); delayMicroseconds(10); digitalWrite(TRIG,LOW);
  unsigned long us=pulseIn(ECHO,HIGH,25000); return us ? us/58 : 999;
}
void setup(){
  pinMode(ENA,OUTPUT);pinMode(IN1,OUTPUT);pinMode(IN2,OUTPUT);pinMode(ENB,OUTPUT);pinMode(IN3,OUTPUT);pinMode(IN4,OUTPUT);
  pinMode(TRIG,OUTPUT);pinMode(ECHO,INPUT);bluetooth.begin(9600);stopCar();
}
void loop(){
  if(bluetooth.available()){char cmd=bluetooth.read();
    if(strchr("FfBbLlRrSs",cmd))forward=(cmd=='F'||cmd=='f');
    if(cmd=='F'||cmd=='f')drive(1,1);
    else if(cmd=='B'||cmd=='b')drive(-1,-1);
    else if(cmd=='L'||cmd=='l')drive(-1,1);
    else if(cmd=='R'||cmd=='r')drive(1,-1);
    else if(cmd=='S'||cmd=='s')stopCar();
  }
  // Safety stop only while moving forward, so you can still reverse or turn away.
  if(forward && distanceCm()<15){stopCar();forward=false;}
}
