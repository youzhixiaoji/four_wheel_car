// 有只小鸡的四轮小车
//
#include "taskMotor.h"
#include "taskServo.h"
#include "serialEvent.h"








char command;
   

void setup() {

// 初始化串口通信，用于调试
  Serial.begin(115200);
  //串口事件初始化
  serialEventinit();
//初始化轮毂电机
  motorinit();
//初始化云台舵机
  servoinit();
  //初始化串口命令
  command = 0;

  Serial.println("Four Wheel Car Control System Ready");
}

void loop() {

   if(command == 'w' || command == 's' ||command == 'a' ||command == 'd' ||command == 'r' || command == 'm' ||command == 't' ||command == 'g' || command == 'b'){
    TaskMotor(); 
    command = 0;  
  }
  if(command == 'i' || command == 'k' ||command == 'j' ||command == 'l' || command == 'p'){
    TaskServo(); 
    command = 0;
  }
  
}







