#include <Servo.h>

Servo servoMotor;

// -------- PINOS --------
const int servoPin = 9;
const int trigPin = 7;
const int echoPin = 6;
const int ledPin = 13;

// -------- POSIÇÕES DO SERVO --------
const int FECHADO = 10;
const int ABERTO = 90;

// -------- INTERVALO DE 12 HORAS --------
const unsigned long intervalo = 43200000UL;

unsigned long ultimoCiclo = 0;

void setup() {

  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);

  servoMotor.attach(servoPin);

  // Posição inicial
  delay(1500);
  servoMotor.write(FECHADO);
  delay(1000);
}

int medirDistancia() {

  long duracao;

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duracao = pulseIn(echoPin, HIGH);

  int distancia = duracao * 0.034 / 2;

  return distancia;
}

void alimentar() {

  Serial.println("ABRIR");
  servoMotor.write(ABERTO);
  delay(1000);

  Serial.println("FECHAR");
  servoMotor.write(FECHADO);
}

void loop() {

  // -------- SENSOR E LED --------
  int distancia = medirDistancia();

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // Acende LED quando a distância é >= 15 cm
  if (distancia >= 15) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  // -------- ALIMENTAÇÃO DE 12 EM 12 HORAS --------
  unsigned long tempoAtual = millis();

  if (tempoAtual - ultimoCiclo >= intervalo) {

    ultimoCiclo = tempoAtual;

    alimentar();
  }

  delay(200);
}