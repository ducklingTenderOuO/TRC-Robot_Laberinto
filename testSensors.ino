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
  pinMode(LED_ON,OUTPUT);
  digitalWrite(LED_ON,1);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(LED_ON,1);
  Serial.print(analogRead(BATTERY )* (3.3/4095.0));
  Serial.print("\t");
  Serial.print(analogRead(IR0));
  Serial.print("\t");
  Serial.print(analogRead(IR1));
  Serial.print("\t");
  Serial.print(analogRead(IR2));
  Serial.print("\t");
  Serial.print(analogRead(IR3));
  Serial.print("\t");
  Serial.print(analogRead(IR4));
  Serial.print("\t");
  Serial.print(analogRead(IR5));
  Serial.print("\t");
  Serial.println(analogRead(IR6));
  digitalWrite(LED_ON,0);
  delay(100);
}
