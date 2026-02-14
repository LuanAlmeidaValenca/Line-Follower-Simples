

const int ENA = 10; 
const int IN1 = 9;  const int IN2 = 8;  
const int IN3 = 7;  const int IN4 = 6;  
const int ENB = 5;  
const int SENSOR_PIN = A0; 

const int LIMIAR_PRETO = 600; 
const int VELOCIDADE = 160;     // Velocidade de cruzeiro
const int VEL_CURVA = 140;      // Velocidade para girar buscando a linha
const int TEMPO_BUSCA = 600;    // Tempo da primeira tentativa

// false = Esquerda, true = Direita
// Começamos com false como padrão
bool ultimaCorrecaoFoiDireita = false; 

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(SENSOR_PIN, INPUT);

  Serial.begin(9600);
}

void loop() {
  Serial.println(analogRead(SENSOR_PIN));
  if (analogRead(SENSOR_PIN) > LIMIAR_PRETO) {
    frente();
  } else {
    realizarBusca();
  }
}

// Movimento

void frente() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, VELOCIDADE);
  analogWrite(ENB, VELOCIDADE);
  Serial.println("Frente");
}

void parar() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  Serial.println("Parou");
}

// Gira sentido horário 
void girarDireita() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); // Motor A Frente
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);  // Motor B Trás 
  analogWrite(ENA, VEL_CURVA);
  analogWrite(ENB, VEL_CURVA);
  Serial.println("Direita");
}

// Gira sentido anti-horário 
void girarEsquerda() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);  // Motor A Trás
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); // Motor B Frente
  analogWrite(ENA, VEL_CURVA);
  analogWrite(ENB, VEL_CURVA);
  Serial.println("Esquerda");
}

void realizarBusca() {
  parar();
  delay(50); // Estabilização
  Serial.println("Busca Pendular Iniciada");

  int multiplicador = 1;
  int limiteMaximo = 6; // Limite para evitar fazer 180º na pista

  while (multiplicador <= limiteMaximo) {
    int tempoTurno = TEMPO_BUSCA * multiplicador;

    if (ultimaCorrecaoFoiDireita) {
      Serial.print("Esquerda: "); Serial.println(tempoTurno);
      if (tentarEsquerda(tempoTurno)) { 
        ultimaCorrecaoFoiDireita = false; 
        return; 
      }
      multiplicador++;
      
      tempoTurno = TEMPO_BUSCA * multiplicador;
      Serial.print("Direita: "); Serial.println(tempoTurno);
      if (tentarDireita(tempoTurno)) { 
        ultimaCorrecaoFoiDireita = true; 
        return; 
      }
      multiplicador++;
      
    } else {
      Serial.print("Direita: "); Serial.println(tempoTurno);
      if (tentarDireita(tempoTurno)) { 
        ultimaCorrecaoFoiDireita = true; 
        return; 
      }
      multiplicador++;

      tempoTurno = TEMPO_BUSCA * multiplicador;
      Serial.print("Esquerda: "); Serial.println(tempoTurno);
      if (tentarEsquerda(tempoTurno)) { 
        ultimaCorrecaoFoiDireita = false; 
        return; 
      }
      multiplicador++;
    }
  }

  // Se o while terminar sem dar "return", o robô atingiu o limiteMaximo
  // Significa que ele se perdeu de vez, ele trava para não fazer o percurso ao contrário
  Serial.println("Linha perdida. Fim de curso por seguranca.");
  parar();
  while(true); // Fica travado aqui até ser resetado no botão do Arduino
}

// Retorna true se achou a linha, false se acabou o tempo
bool tentarEsquerda(int tempo) {
  unsigned long inicio = millis();
  while (millis() - inicio < tempo) {
    girarEsquerda();
    if (analogRead(SENSOR_PIN) > LIMIAR_PRETO) return true;
  }
  return false;
}

bool tentarDireita(int tempo) {
  unsigned long inicio = millis();
  while (millis() - inicio < tempo) {
    girarDireita();
    if (analogRead(SENSOR_PIN) > LIMIAR_PRETO) return true;
  }
  return false;
}