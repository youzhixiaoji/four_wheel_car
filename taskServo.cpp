#include <Arduino.h>
#include <Servo.h>


Servo s_h,s_v;
const int SERVO_PIN_H = 12;
const int SERVO_PIN_V = 13;
const int MIN_ANG   = 0;          // 角度下限
const int MAX_ANG   = 180;        // 角度上限

// 旋转速度设置：每步几度、每步间隔多久
const int STEP_DEG_H      = 1;      // 每次增量1°
const int STEP_DEG_V      = 1;      // 每次增量1°
const unsigned long STEP_INTERVAL = 60; // 每60ms加1° ≈ 17°/秒


unsigned long lastStepMs = 0;
unsigned long nextStepMs = 0;
char cmd = 0;
int currentAngle_h = 90,currentAngle_v = 90;   



void servoinit(){

  //舵机初始化
  s_h.attach(SERVO_PIN_H);
  s_v.attach(SERVO_PIN_V);
  s_h.write(currentAngle_h); 
  s_v.write(currentAngle_v);
  Serial.print("currentAngle_h = ");
  Serial.println(currentAngle_h);
  Serial.print("currentAngle_v = ");
  Serial.println(currentAngle_v);
  Serial.println("servoinit init done ");
}





//云台上转
void up(){
 Serial.println("up Servo");
    if (nextStepMs - lastStepMs >= STEP_INTERVAL) {
      lastStepMs = nextStepMs;
      // 选择转向：这里示例为“越按越大”，到头停住
      if (currentAngle_v - STEP_DEG_V >= MIN_ANG) {
        currentAngle_v -= STEP_DEG_V;
        s_v.write(currentAngle_v);
      }
    }
}


//云台下转
void down(){
Serial.println("down Servo");
  if (nextStepMs - lastStepMs >= STEP_INTERVAL) {
   lastStepMs = nextStepMs;
      // 选择转向：这里示例为“越按越大”，到头停住
      if (currentAngle_v + STEP_DEG_V <= MAX_ANG) {
        currentAngle_v += STEP_DEG_V;
        s_v.write(currentAngle_v);
      }
    }
}

//云台左转
void left(){
Serial.println("left Servo");
  if (nextStepMs - lastStepMs >= STEP_INTERVAL) {
   lastStepMs = nextStepMs;
      // 选择转向：这里示例为“越按越大”，到头停住
      if (currentAngle_h + STEP_DEG_H <= MAX_ANG) {
        currentAngle_h += STEP_DEG_H;
        s_h.write(currentAngle_h);
      }
    }
  
}

//云台右转
void right(){
Serial.println("right Servo");
  if (nextStepMs - lastStepMs >= STEP_INTERVAL) {
   lastStepMs = nextStepMs;
      // 选择转向：这里示例为“越按越大”，到头停住
      if (currentAngle_h - STEP_DEG_H >= MIN_ANG) {
        currentAngle_h -= STEP_DEG_H;
        s_h.write(currentAngle_h);
      }
    }
  
}




//云台开启转动
void startServo(char cmd){
  Serial.println("turnon Servo");
  nextStepMs = millis();
    if (cmd == 'i') {
      up();
    }else if(cmd == 'k'){
      down();
    }else if(cmd == 'j'){
      left();
    }else if(cmd == 'l'){
      right();
    }       
}



extern char command;

void TaskServo(){
  // 测试各个方向的运动，每种动作持续2秒
  Serial.print("TaskServo command = ");
  Serial.println(command);
  lastStepMs = 0;
  nextStepMs = 0;
  for (;;) {
    if(command == 'p'){//收到字符p，云台停止
      break;
    }
    startServo(command);
  }
}
