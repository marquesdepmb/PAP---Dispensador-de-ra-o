# PAP---Dispensador-de-ra-o
1. Biblioteca utilizada
#include <Servo.h>

Esta biblioteca permite controlar o servo motor SG90, possibilitando a definição de ângulos de rotação.

2. Definição dos pinos
const int servoPin = 9;
const int trigPin = 7;
const int echoPin = 6;
const int ledPin = 13;

São definidos os pinos do Arduino onde cada componente está ligado. O servo motor está ligado ao pino 9, o sensor ultrassónico utiliza os pinos 7 e 6, e o LED está ligado ao pino 13.

3. Posições do servo motor
const int FECHADO = 10;
const int ABERTO = 90;

São definidos os ângulos de funcionamento do servo. O valor FECHADO representa a posição de repouso e o valor ABERTO representa a posição de libertação da ração.

4. Sistema de tempo
const unsigned long intervalo = 43200000UL;
unsigned long ultimoCiclo = 0;

O intervalo corresponde a 12 horas em milissegundos. A variável ultimoCiclo guarda o último momento em que o sistema de alimentação foi ativado.

5. Função setup
void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);

  servoMotor.attach(servoPin);

  delay(1500);
  servoMotor.write(FECHADO);
  delay(1000);
}

Esta função é executada apenas uma vez quando o sistema é ligado. Inicializa a comunicação serial, define os modos dos pinos, liga o servo motor e coloca-o na posição inicial de fecho.

6. Função de medição de distância
int medirDistancia() {

Esta função é responsável por medir a distância entre o sensor ultrassónico e a superfície da ração.

O sensor emite um sinal através do pino TRIG e recebe o sinal refletido pelo pino ECHO. O tempo de retorno é convertido em distância em centímetros.

7. Sistema de LED
if (distancia >= 15) {
  digitalWrite(ledPin, HIGH);
} else {
  digitalWrite(ledPin, LOW);
}

O LED é ativado quando a distância é igual ou superior a 15 cm, indicando que o nível de ração está baixo.

8. Função de alimentação
void alimentar() {
  servoMotor.write(ABERTO);
  delay(1000);
  servoMotor.write(FECHADO);
}

Esta função controla o servo motor. O sistema abre o mecanismo para libertar a ração, aguarda 1 segundo e volta a fechar.

9. Loop principal
void loop() {

O loop executa continuamente as funções principais do sistema. O sensor ultrassónico é lido constantemente e o LED é atualizado em tempo real.

O sistema verifica também se já passaram 12 horas desde a última ativação. Caso isso aconteça, o servo motor executa novamente o ciclo de alimentação.

10. Funcionamento geral

O sistema monitoriza continuamente o nível de ração, indica quando está baixo através de um LED e distribui comida automaticamente de 12 em 12 horas.
