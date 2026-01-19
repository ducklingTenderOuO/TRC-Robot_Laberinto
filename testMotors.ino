//Board Node32s


#define PUSH 12
#define BATTERY 13
#define LED 05
#define MOTOR_RIGHT_POSITIVE 16
#define MOTOR_RIGHT_NEGATIVE 17
#define MOTOR_RIGHT_A 35
#define MOTOR_RIGHT_B 34
#define MOTOR_LEFT_POSITIVE 04
#define MOTOR_LEFT_NEGATIVE 18
#define MOTOR_LEFT_A 23
#define MOTOR_LEFT_B 19

#define IR0 36
#define IR1 33
#define IR2 25
#define IR3 26
#define IR4 27
#define IR5 32
#define IR6 39
#define LED_ON 14

#define FREQUENCY_PWM 4000
#define RESOLUTION_PWM 8

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);
  Serial.println("Iniciando");

  ledcAttach(MOTOR_RIGHT_POSITIVE, FREQUENCY_PWM, RESOLUTION_PWM);
  ledcAttach(MOTOR_RIGHT_NEGATIVE, FREQUENCY_PWM, RESOLUTION_PWM);
  ledcAttach(MOTOR_LEFT_POSITIVE, FREQUENCY_PWM, RESOLUTION_PWM);
  ledcAttach(MOTOR_LEFT_NEGATIVE, FREQUENCY_PWM, RESOLUTION_PWM);
  ledcWrite(MOTOR_RIGHT_POSITIVE, 0);
  ledcWrite(MOTOR_RIGHT_NEGATIVE, 0);
  ledcWrite(MOTOR_LEFT_POSITIVE, 0);
  ledcWrite(MOTOR_LEFT_NEGATIVE, 0);
  pinMode(PUSH, INPUT_PULLUP);
  pinMode(LED, OUTPUT);

  digitalWrite(LED, HIGH);

}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println(digitalRead(PUSH));
  avanzar();
  delay(3000);
  avanzarIzquierda();
  delay(3000);
  avanzarDerecha();  
  delay(3000);
  retrocederIzquierda();
  delay(3000);
  retrocederDerecha();  
  delay(3000);
}

void avanzar(){
  setMotors(200, 200);
}

void avanzarIzquierda(){
  setMotors(80, 180);
}

void avanzarDerecha(){
  setMotors(150, 100);
}

void retrocederIzquierda(){
  setMotors(-80, -180);
}

void retrocederDerecha(){
  setMotors(-150, -100);
}

void setMotors(int speedLeft, int speedRight) {
  setMotor(MOTOR_LEFT_POSITIVE, MOTOR_LEFT_NEGATIVE, speedLeft);
  setMotor(MOTOR_RIGHT_POSITIVE, MOTOR_RIGHT_NEGATIVE, speedRight);
}

void setMotor(int motorPin1, int motorPin2, int speed) {
  if (speed > 255)
    speed = 255;
  if (speed < -255)
    speed = -255;

      if (speed > 0) {
    ledcWrite(motorPin1, speed);
    ledcWrite(motorPin2, 0);
  } else if (speed < 0) {
    ledcWrite(motorPin1, 0);
    ledcWrite(motorPin2, -speed);
  } else {
    ledcWrite(motorPin1, 0);
    ledcWrite(motorPin2, 0);
  }
}