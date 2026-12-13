#include <Servo.h>
#include <math.h>

#define delay_time 100
#define LEFT -1
#define RIGHT 1
//#define dist_from_ground 0.5

int pinLeg[4][2]={5,16,
                  4,2,
                  12,14,
                  13,15};

float angles[4][2]={80,90,90,90,90,90,90,90};
float rise[4][2]={80,180,
                  90,0,
                  90,0,
                  90,180};

float nextangles[4][2];
char activator[4][2]={0,0,0,0,0,0,0,0};

Servo servos[4][2];

void setup() {
  for(int i=0;i<4;i++){
    for(int j=0;j<2;j++){
      servos[i][j].attach(pinLeg[i][j]);
      //servos[i][j].write(90);
    }
  }
  arise();
  spread();
}

void standby() {
  for(int j=0;j<4;j++){
        for(int k=0;k<2;k++){
          servos[j][k].write(angles[j][k]);
          delay(delay_time);
        }
      }
}

void loop() {
  //walk();
  rotate(LEFT);
}

void moveServo(float target_angle[4][2]){
    for(int i=0;i<4;i++){
      for(int j=0;j<2;j++){
        angles[i][j]=target_angle[i][j];
        servos[i][j].write(angles[i][j]);
      }
    }
    delay(2*delay_time);

}

void arise(){
  moveServo(rise);
}

void spread(){
  angles[0][0]-=30;
  angles[1][0]+=30;
  angles[2][0]+=30;
  angles[3][0]-=30;
  moveServo(angles);
}

void walk(){
  angles[2][1]+=45;
  angles[1][1]+=45;
  moveServo(angles);
  angles[2][0]+=45;
  angles[1][0]-=45;
  moveServo(angles);
  angles[2][1]-=45;
  angles[1][1]-=45;
  moveServo(angles);
  angles[2][0]-=45;
  angles[1][0]+=45;
  moveServo(angles);
  delay(3*delay_time);

  angles[0][1]-=45;
  angles[3][1]-=45;
  moveServo(angles);
  angles[0][0]-=45;
  angles[3][0]+=45;
  moveServo(angles);
  angles[0][1]+=45;
  angles[3][1]+=45;
  moveServo(angles);
  angles[0][0]+=45;
  angles[3][0]-=45;
  moveServo(angles);
  delay(3*delay_time);

}

void rotate(int dir){
  angles[2][1]+=-dir*20;
  angles[1][1]+=20;
  moveServo(angles);
  angles[2][0]+=-dir*20;
  angles[1][0]-=dir*20;
  moveServo(angles);
  angles[2][1]-=20;
  angles[1][1]-=20;
  moveServo(angles);
  angles[2][0]-=-dir*20;
  angles[1][0]+=dir*20;
  moveServo(angles);
  delay(3*delay_time);

  angles[0][1]-=20;
  angles[3][1]-=20;
  moveServo(angles);
  angles[0][0]-=dir*20;
  angles[3][0]+=-dir*20;
  moveServo(angles);
  angles[0][1]+=20;
  angles[3][1]+=20;
  moveServo(angles);
  angles[0][0]+=dir*20;
  angles[3][0]-=-dir*20;
  moveServo(angles);
  delay(3*delay_time);
}