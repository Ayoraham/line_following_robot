#include <Arduino.h>


const int IN1 = 7;
const int IN2 = 11;
const int IN3 = 10;
const int IN4 = 4;
const int ENA = 5;
const int ENB = 6;
const int right = A0;     
const int left = A2; 
int last_turned= 0;


const int line_threshold = 200;  
const int fwd_speed  = 200;
const int turn_speed = 210;      


void setspeed(int a, int b) {
  analogWrite(ENA, a);
  analogWrite(ENB, b);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void forward() {
  setspeed(fwd_speed, fwd_speed);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void pivotleft() {
  setspeed(fwd_speed, fwd_speed-80);
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void pivotright() {
  setspeed(fwd_speed-80, fwd_speed);
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void spinleft(int turn_speed) {
  setspeed(turn_speed, turn_speed);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);  digitalWrite(IN4, LOW);
}

void spinright(int turn_speed) {
  setspeed(turn_speed, turn_speed);
  digitalWrite(IN1, HIGH);  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void setup() {

  TCCR0B = TCCR0B & B11111000 | B00000010;

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(right, INPUT);
  pinMode(left, INPUT);
  


  Serial.begin(9600);
  stopMotors();
  delay(3000);                    
}



void loop() {
  bool righter  = analogRead(right) > line_threshold;
  bool lefter = analogRead(left) > line_threshold;

  Serial.print("Right: "); Serial.print(righter);
  Serial.print(" Left: "); Serial.println(lefter);
  if (righter && lefter) {
    forward();
  }else if (righter) {
    stopMotors();
    spinright(200);
    last_turned= 1;
  }else if (lefter) {
    stopMotors();
    spinleft(200); 
    last_turned= -1;

  }
  else{
    if (last_turned>0) {
      spinright(225);
    }else if (last_turned < 0) {
      spinleft(225);
    }
    else{
    stopMotors();
  }    
}
}