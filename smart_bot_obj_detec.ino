#include <Servo.h>

Servo myservo;

const int trigPin = 9;
const int echoPin = 10;
const int m1_t1 = 7;
const int m1_t2 = 8;
const int m2_t1 = 11;
const int m2_t2 = 12;
const int pwm1 = 5; 
const int pwm2 = 6; 

int max_dis = 45;  
bool rgt_flg = false;
bool lft_flg = false;

int speed1 = 150; 
int speed2 = 200; 

void frd(int speed) {
  digitalWrite(m1_t1, HIGH);
  digitalWrite(m1_t2, LOW);
  digitalWrite(m2_t1, HIGH);
  digitalWrite(m2_t2, LOW);

  analogWrite(pwm1, speed);
  analogWrite(pwm2, speed);
  Serial.println("Forward");
}

void bck(int speed) {
  digitalWrite(m1_t1, LOW);
  digitalWrite(m1_t2, HIGH);
  digitalWrite(m2_t1, LOW);
  digitalWrite(m2_t2, HIGH);

  analogWrite(pwm1, speed);
  analogWrite(pwm2, speed);
  Serial.println("Backward");
}

void lft(int speed) {
  digitalWrite(m1_t1, LOW);
  digitalWrite(m1_t2, HIGH);
  digitalWrite(m2_t1, HIGH);
  digitalWrite(m2_t2, LOW);

  analogWrite(pwm1, speed);
  analogWrite(pwm2, speed);
  Serial.println("Left");
}

void rgt(int speed) {
  digitalWrite(m1_t1, HIGH);
  digitalWrite(m1_t2, LOW);
  digitalWrite(m2_t1, LOW);
  digitalWrite(m2_t2, HIGH);

  analogWrite(pwm1, speed);
  analogWrite(pwm2, speed);
  Serial.println("Right");
}

void stop() {
  digitalWrite(m1_t1, LOW);
  digitalWrite(m1_t2, LOW);
  digitalWrite(m2_t1, LOW);
  digitalWrite(m2_t2, LOW);
  Serial.println("Stop");
}

int msr_dis() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);
  return distance;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);

  myservo.attach(3);
  myservo.write(90); 

  pinMode(m1_t1, OUTPUT);
  pinMode(m1_t2, OUTPUT);
  pinMode(m2_t1, OUTPUT);
  pinMode(m2_t2, OUTPUT);
  pinMode(pwm1, OUTPUT);
  pinMode(pwm2, OUTPUT);
}

int max_count = 0;

void loop() {
  rgt_flg = false;
  lft_flg = false;

  int distance = msr_dis();

  if (distance < max_dis) {
    stop();
    myservo.write(180); 
    delay(500);
    int leftDistance = msr_dis();

    myservo.write(0); 
    delay(500);
    int rightDistance = msr_dis();

    myservo.write(90); 
    delay(500);

    if (leftDistance >= max_dis) {
      lft_flg = true;
    }
    if (rightDistance >= max_dis) {
      rgt_flg = true;
    }

    if (!lft_flg && !rgt_flg) {
      bck(speed1);
      delay(500);
      stop();
      delay(500);
      if(max_count > 2){
        lft(speed1); 
        delay(1000);
        max_count = 0;
      } else {
        rgt(speed1); 
        delay(1000);
        max_count ++;      
      }
    } else if (lft_flg) {
      lft(speed1); 
      delay(1000);
    } else if (rgt_flg) {
      rgt(speed1); 
      delay(1000);
    }
    stop();
  } else {
    frd(constrain(map(distance, max_dis, 150, 100, speed2), 100, speed2));

  }

  delay(100);
}
