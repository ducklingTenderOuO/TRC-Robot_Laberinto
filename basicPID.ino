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

#define UMBRAL_PARED_FRONTAL 3000 // 2500
#define UMBRAL_PARED_LATERAL 1500

enum Estado {
  SEGUIR_PASILLO,
  GIRAR_IZQUIERDA,
  GIRAR_DERECHA,
  GIRAR_180,
  DETENIDO
};

Estado estadoActual = SEGUIR_PASILLO;

float errorA = 0;
float errorI = 0;

struct Paredes {
  bool izquierda;
  bool frente;
  bool derecha;
};

void setup() {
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

  while (digitalRead(PUSH)) {
    //digitalWrite(LED_ON, 1);
    Serial.print(analogRead(BATTERY) * (3.3 / 4095.0));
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
    digitalWrite(LED_ON, 0);
  }
  
  for (int k = 0; k < 5; k++) {
    digitalWrite(LED, HIGH);
    delay(500);
    digitalWrite(LED, LOW);
    delay(500);
  }
}

void loop() {
  Serial.println(digitalRead(PUSH));
  Paredes paredes = detectarParedes();
  
  switch(estadoActual) {
    case SEGUIR_PASILLO:
      seguirPasillo();
      if (hayInterseccion(paredes)) {
        tomarDecision(paredes);
      }
      break;
      
    case GIRAR_IZQUIERDA:
      ejecutarGiroIzquierda();
      break;
      
    case GIRAR_DERECHA:
      ejecutarGiroDerecha();
      break;
      
    /*case GIRAR_180:
      ejecutarGiro180();
      break;
      
    case DETENIDO:
      setMotors(0, 0);
      break;*/
  }
}

Paredes detectarParedes() {
  Paredes p;
  int ir0 = analogRead(IR0);
  int ir1 = analogRead(IR1);
  int ir3 = analogRead(IR3);
  int ir4 = analogRead(IR4);
  int ir5 = analogRead(IR5);
  int ir6 = analogRead(IR6);
  
  p.izquierda = (ir6 > UMBRAL_PARED_LATERAL || ir5 > UMBRAL_PARED_LATERAL);
  p.frente = (ir3 > UMBRAL_PARED_FRONTAL || ir4 > UMBRAL_PARED_FRONTAL);
  p.derecha = (ir0 > UMBRAL_PARED_LATERAL || ir1 > UMBRAL_PARED_LATERAL);
  
  return p;
}

bool hayInterseccion(Paredes p) {
  return (!p.izquierda || !p.derecha || p.frente);
}

void seguirPasillo() {
  float kp = 0.08;
  float ki = 0;
  float kd = 0.004;
  
  int ir0 = analogRead(IR0);
  int ir1 = analogRead(IR1);
  int ir5 = analogRead(IR5);
  int ir6 = analogRead(IR6);
  
  int errorDerecha = (ir0 + ir1) / 2;
  int errorIzquierda = (ir5 + ir6) / 2;
  
  float error = errorIzquierda - errorDerecha;
  float errorD = error - errorA;
  float u = kp * error + ki * errorI + kd * errorD;
  errorA = error;
  errorI += error;
  
  int baseSpeed = 100;
  if (u > 0)
    setMotors(baseSpeed, baseSpeed - u);
  else
    setMotors(baseSpeed + u, baseSpeed);
}

void tomarDecision(Paredes p) {
  if (!p.izquierda) {
    estadoActual = GIRAR_IZQUIERDA;
  } else if (!p.frente) {
    estadoActual = SEGUIR_PASILLO;
  } else if (!p.derecha) {
    estadoActual = GIRAR_DERECHA;
  } else {
    estadoActual = GIRAR_180;
  }
}

void ejecutarGiroIzquierda() {
  setMotors(60, 100);
  delay(500);
  estadoActual = SEGUIR_PASILLO;
}

void ejecutarGiroDerecha() {
  setMotors(70, 90);
  delay(500);
  estadoActual = SEGUIR_PASILLO;
}

void ejecutarGiro180() {
  setMotors(80, 80);
  delay(1000);
  estadoActual = SEGUIR_PASILLO;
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