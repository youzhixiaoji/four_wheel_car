 #include <Arduino.h>
// // 引脚定义

// /*      _
//        / \   车头
// 2 3  O --- O  4 5
//         |
// 6 7  O --- O  8 9
// */

// 左前轮电机
const int LF_IN1 = 2;
const int LF_IN2 = 3;

// 右前轮电机
const int RF_IN1 = 4;
const int RF_IN2 = 5;

// 左后轮电机
const int LB_IN1 = 6;
const int LB_IN2 = 7;

// 右后轮电机
const int RB_IN1 = 8;
const int RB_IN2 = 9;


// 电机速度控制参数,PWM值，控制电机转速
const int MOTOR_SPEED_HIGH = 1;//200;   // 高速
const int MOTOR_SPEED_MEDIUM = 1;//150; // 中速
const int MOTOR_SPEED_LOW = 1;//100;    // 低速
int currentSpeed = MOTOR_SPEED_MEDIUM; // 当前速度，默认中速



void motorinit(){

  // 初始化所有电机控制引脚为输出模式
  pinMode(LF_IN1, OUTPUT);
  pinMode(LF_IN2, OUTPUT);
  pinMode(RF_IN1, OUTPUT);
  pinMode(RF_IN2, OUTPUT);
  pinMode(LB_IN1, OUTPUT);
  pinMode(LB_IN2, OUTPUT);
  pinMode(RB_IN1, OUTPUT);
  pinMode(RB_IN2, OUTPUT);

  Serial.println("motorinit init done ");
}




// 设置速度函数
void setSpeed(int speed) {
  currentSpeed = speed;
}

//analogWrite替换为digitalWrite
// 前进函数
void forward() {
  Serial.println("Moving Forward");
  
  // 左前轮正转
  digitalWrite(LF_IN1, currentSpeed);
  digitalWrite(LF_IN2, 0);
  
  // 右前轮正转
  digitalWrite(RF_IN1, currentSpeed);
  digitalWrite(RF_IN2, 0);
  
  // 左后轮正转
  digitalWrite(LB_IN1, 0);
  digitalWrite(LB_IN2, currentSpeed);
  
  // 右后轮正转
  digitalWrite(RB_IN1, 0);
  digitalWrite(RB_IN2, currentSpeed);
}

// 后退函数
void backward() {
  Serial.println("Moving Backward");
  
  // 左前轮反转
  digitalWrite(LF_IN1, 0);
  digitalWrite(LF_IN2, currentSpeed);
  
  // 右前轮反转
  digitalWrite(RF_IN1, 0);
  digitalWrite(RF_IN2, currentSpeed);
  
  // 左后轮反转
  digitalWrite(LB_IN1, currentSpeed);
  digitalWrite(LB_IN2, 0);
  
  // 右后轮反转
  digitalWrite(RB_IN1, currentSpeed);
  digitalWrite(RB_IN2, 0);
}

// 左转函数
void turnLeft() {
  Serial.println("Turning Left");
  
  // 左侧车轮（左前和左后）停止
  digitalWrite(LF_IN1, 0);
  digitalWrite(LF_IN2, 0);
  digitalWrite(LB_IN1, 0);
  digitalWrite(LB_IN2, 0);
  
  // 右侧车轮（右前和右后）正转
  digitalWrite(RF_IN1, currentSpeed);
  digitalWrite(RF_IN2, 0);
  digitalWrite(RB_IN1, 0);
  digitalWrite(RB_IN2, currentSpeed);
}

// 右转函数
void turnRight() {
  Serial.println("Turning Right");
  
  // 左侧车轮（左前和左后）正转
  digitalWrite(LF_IN1, currentSpeed);
  digitalWrite(LF_IN2, 0);
  digitalWrite(LB_IN1, 0);
  digitalWrite(LB_IN2, currentSpeed);
  
  // 右侧车轮（右前和右后）停止
  digitalWrite(RF_IN1, 0);
  digitalWrite(RF_IN2, 0);
  digitalWrite(RB_IN1, 0);
  digitalWrite(RB_IN2, 0);
}

// 刹车函数
void stopMove() {
  Serial.println("Stop move");
  
  // 所有车轮急刹车
  digitalWrite(LF_IN1, 1);
  digitalWrite(LF_IN2, 1);
  digitalWrite(RF_IN1, 1);
  digitalWrite(RF_IN2, 1);
  digitalWrite(LB_IN1, 1);
  digitalWrite(LB_IN2, 1);
  digitalWrite(RB_IN1, 1);
  digitalWrite(RB_IN2, 1);
}

// 保持滑动
 void KeepMove(){
  Serial.println("Keep Moving");
  // 所有车轮滑动到停止
  digitalWrite(LF_IN1, 0);
  digitalWrite(LF_IN2, 0);
  digitalWrite(RF_IN1, 0);
  digitalWrite(RF_IN2, 0);
  digitalWrite(LB_IN1, 0);
  digitalWrite(LB_IN2, 0);
  digitalWrite(RB_IN1, 0);
  digitalWrite(RB_IN2, 0);
}










//mnotor开启转动
void startMotor(char cmd){
  Serial.println("turnon Servo");
    if (cmd == 'w') {
      forward();//前进
    }else if(cmd == 's'){
      backward();
    }else if(cmd == 'a'){
      turnLeft();
    }else if(cmd == 'd'){
      turnRight();
    }       
}




extern char command;

void TaskMotor(){

  Serial.print("turnon TaskMotor");
  // 把当前缓冲区里所有已到达的字节都取出来处理
    for (;;) {
    if(command == 'm' || command == 'r'){//收到字符m或r，motor停止
      if(command == 'm')
        KeepMove();
      else if(command == 'r')
        stopMove();
      break;
    }
    startMotor(command);
  }
}





