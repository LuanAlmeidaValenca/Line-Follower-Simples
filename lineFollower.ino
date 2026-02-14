#include <stdbool.h>

// Pinagem
#define IR_PIN 2
#define PIN_IN1 9
#define PIN_IN2 10
#define PIN_IN3 11
#define PIN_IN4 12
#define PIN_EN_A 10
#define PIN_EN_B 5

/**
* @brief Estrutura de parâmetro para setup de motores.
*/
typedef struct {
  int in1;
  int in2;
  int en;
} motorConfig;

/**
* @brief Interface de alto nível para manipulação de motor DC
*/
class DCMotor {
  int speed, in1, in2, en;

  public:
    /**
    * @brief Define valores de uma instância de motor e seta pinout.
    *
    * @param spd Velocidade inicial.
    * @param pin1 Pino relativo à entrada IN1.
    * @param pin2 Pino relativo à entrada IN2.
    * @param pin3 Pino de controle PWM.
    */
    void setup(int spd, int pin1, int pin2, int pin3) {
      this->speed = spd;
      this->in1 = pin1;
      this->in2 = pin2;
      this->en = pin3;

      pinMode(pin1, OUTPUT);
      pinMode(pin2, OUTPUT);
      pinMode(pin3, OUTPUT);
    }

    /**
    * @brief Seta um valor de velocidade.
    *
    * @param spd Nova velocidade definida.
    *
    * @details
    * O valor é limitado a 255, teto PWM.
    */
    void setSpeed(int spd) {
      // Limita 'spd' a 255
      this->speed = (spd > 255) ? 255 : spd;
    }

    /**
    * @brief Faz o motor girar para a frente.
    */
    void goForward() {
      digitalWrite(this->in1, HIGH);
      digitalWrite(this->in2, LOW);
      
      analogWrite(this->en, this->speed);
    }

    /**
    * @brief Faz o motor girar para trás.
    */
    void goBackward() {
      digitalWrite(this->in1, LOW);
      digitalWrite(this->in2, HIGH);

      analogWrite(this->en, this->speed);
    }

    /**
    * @brief Faz o motor parar.
    */
    void stop() {
      digitalWrite(this->in1, LOW);
      digitalWrite(this->in2, LOW);
    }
};

/**
* @brief Interface de alto nível para manipulação geral do robô. 
*/
class Core {
  DCMotor Motor1, Motor2;

  public:
    /**
    * @brief Inicializa motores responsáveis pelo movimento do robô.
    */
    setup(int spd, motorConfig cfg1, motorConfig cfg2) {
      this->Motor1.setup(spd, cfg1.in1, cfg1.in2, cfg1.en);
      this->Motor2.setup(spd, cfg2.in1, cfg2.in2, cfg2.en);
    }

    /**
    * @brief Seta um valor de velocidade.
    *
    * @param spd Nova velocidade definida.
    *
    * @details
    * O valor é limitado a 255, teto PWM.
    */
    void setSpeed(int spd) {
      this->Motor1.setSpeed(spd);
      this->Motor2.setSpeed(spd);
    } 

    /**
    * @brief Faz o robô ir para a frente.
    */
    void goForward() {
      this->Motor1.goForward();
      this->Motor2.goForward();
    }

    /**
    * @brief Faz o robô ir para trás.
    */
    void goBackward() {
      this->Motor1.goBackward();
      this->Motor2.goBackward();
    }

    /**
    * @brief Faz o robô parar.
    */
    void stop() {
      this->Motor1.stop();
      this->Motor2.stop();
    }

    /**
    * @brief Faz o robô girar.
    */
    void rotate() {
      this->Motor1.goForward();
      this->Motor2.goBackward();
    }
};

/**
* @brief Interface com o sensor infra-vermelho.
*/
class IRSensor {
  int pin, state;

  public:
    /**
    * @brief Inicializa sensor infra-vermelho.
    */
    setup(int pin) {
      this->pin = pin;
      pinMode(pin, INPUT);
    }

    /**
    * @brief Detecta linha e seta variável de estado do sensor.
    */
    void detectLine() {
      this->state = digitalRead(pin);
    }

    /**
    * @brief Getter para obtensão de último estado detectado do sensor.
    *
    * @return último estado detectado.
    */
    bool getState() {
      return this->state;
    }
};

IRSensor sensor;
Core core;

void setup() {
  int baseSpeed = 255;
  motorConfig cfg1 { PIN_IN1, PIN_IN2, PIN_EN_A };
  motorConfig cfg2 { PIN_IN3, PIN_IN4, PIN_EN_B };

  sensor.setup(IR_PIN);
  core.setup(baseSpeed, cfg1, cfg2);
  Serial.begin(9600);
}

void loop() {
  sensor.detectLine();
  
  if (sensor.getState()) {
    Serial.println("Linha encontrada");
  } else {
    core.goForward();
    //core.stop();
    //core.rotate();
    Serial.println("Buscando linha...");
  }

  delay(10);
}

