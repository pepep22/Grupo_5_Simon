
#include <LiquidCrystal.h>

LiquidCrystal lcd(22, 23, 24, 25, 26, 27);

int touch1 = 3;
int touch2 = 5;
int touch3 = 9;
int touch4 = 4;
int touch5 = 14;
int touch6 = 21;
int touch7 = 19;

int BUZZ = 16;

int rojo[7] = {28, 31, 34, 37, 40, 43, 46};
int verde[7] = {29, 32, 35, 38, 41, 44, 47};
int azul[7] = {30, 33, 36, 39, 42, 45, 48};

int cerradura1;
int cerradura2;
int cerradura3;
int cerradura4;
int cerradura5;
int cerradura6;
int cerradura7;

int secuencia[100];
int nivel = 1;
int respuesta;
int i;
int puntos = 0;

void setup() {
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.print("Simon Dice");
  lcd.setCursor(0, 1);
  lcd.print("Puntos: 0");

  pinMode(touch1, INPUT);
  pinMode(touch2, INPUT);
  pinMode(touch3, INPUT);
  pinMode(touch4, INPUT);
  pinMode(touch5, INPUT);
  pinMode(touch6, INPUT);
  pinMode(touch7, INPUT);

  pinMode(BUZZ, OUTPUT);

  for (int j = 0; j < 7; j++) {
    pinMode(rojo[j], OUTPUT);
    pinMode(verde[j], OUTPUT);
    pinMode(azul[j], OUTPUT);
  }

  randomSeed(analogRead(A0));

  secuencia[0] = random(1, 8);
}

void loop() {

  for (i = 0; i < nivel; i++) {
    prenderLed(secuencia[i]);
    delay(500);
    apagarLeds();
    delay(300);
  }

  for (i = 0; i < nivel; i++) {
    respuesta = esperarSensor();

    if (respuesta != secuencia[i]) {

      puntos = 0;
      nivel = 1;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Patron incorrecto");
      lcd.setCursor(0, 1);
      lcd.print("Perdiste todos tus puntos");

      melody2();
      delay(2000);

      secuencia[0] = random(1, 8);

      return;
    }
  }

  puntos++;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ganaste 1 punto");
  lcd.setCursor(0, 1);
  lcd.print("Total: ");
  lcd.print(puntos);

  melody1();
  delay(2000);

  if (nivel < 100) {
    nivel++;
    secuencia[nivel - 1] = random(1, 8);
  }
  else {
    lcd.clear();
    lcd.print("Juego completado");
    lcd.setCursor(0, 1);
    lcd.print("Total: ");
    lcd.print(puntos);

    delay(3000);

    nivel = 1;
    secuencia[0] = random(1, 8);
  }
}

void prenderLed(int numero) {
  apagarLeds();

  if (numero == 1) {
    digitalWrite(rojo[0], HIGH);
  }

  if (numero == 2) {
    digitalWrite(verde[1], HIGH);
  }

  if (numero == 3) {
    digitalWrite(azul[2], HIGH);
  }

  if (numero == 4) {
    digitalWrite(rojo[3], HIGH);
    digitalWrite(verde[3], HIGH);
  }

  if (numero == 5) {
    digitalWrite(verde[4], HIGH);
    digitalWrite(azul[4], HIGH);
  }

  if (numero == 6) {
    digitalWrite(rojo[5], HIGH);
    digitalWrite(azul[5], HIGH);
  }

  if (numero == 7) {
    digitalWrite(rojo[6], HIGH);
    digitalWrite(verde[6], HIGH);
    digitalWrite(azul[6], HIGH);
  }
}

void apagarLeds() {
  for (int j = 0; j < 7; j++) {
    digitalWrite(rojo[j], LOW);
    digitalWrite(verde[j], LOW);
    digitalWrite(azul[j], LOW);
  }
}

void melody1() {
  tone(BUZZ, 523, 150);
  delay(150);
  tone(BUZZ, 659, 150);
  delay(150);
  tone(BUZZ, 784, 150);
  delay(150);
  tone(BUZZ, 1046, 300);
  delay(250);
  noTone(BUZZ);
}

void melody2() {
  tone(BUZZ, 584, 150);
  delay(150);
  tone(BUZZ, 459, 150);
  delay(150);
  tone(BUZZ, 323, 150);
  delay(250);
  noTone(BUZZ);
}

int esperarSensor() {
  while (true) {

    cerradura1 = digitalRead(touch1);
    cerradura2 = digitalRead(touch2);
    cerradura3 = digitalRead(touch3);
    cerradura4 = digitalRead(touch4);
    cerradura5 = digitalRead(touch5);
    cerradura6 = digitalRead(touch6);
    cerradura7 = digitalRead(touch7);

    if (cerradura1 == HIGH) {
      prenderLed(1);
      delay(300);
      apagarLeds();
      while (digitalRead(touch1) == HIGH) {}
      return 1;
    }

    if (cerradura2 == HIGH) {
      prenderLed(2);
      delay(300);
      apagarLeds();
      while (digitalRead(touch2) == HIGH) {}
      return 2;
    }

    if (cerradura3 == HIGH) {
      prenderLed(3);
      delay(300);
      apagarLeds();
      while (digitalRead(touch3) == HIGH) {}
      return 3;
    }

    if (cerradura4 == HIGH) {
      prenderLed(4);
      delay(300);
      apagarLeds();
      while (digitalRead(touch4) == HIGH) {}
      return 4;
    }

    if (cerradura5 == HIGH) {
      prenderLed(5);
      delay(300);
      apagarLeds();
      while (digitalRead(touch5) == HIGH) {}
      return 5;
    }

    if (cerradura6 == HIGH) {
      prenderLed(6);
      delay(300);
      apagarLeds();
      while (digitalRead(touch6) == HIGH) {}
      return 6;
    }

    if (cerradura7 == HIGH) {
      prenderLed(7);
      delay(300);
      apagarLeds();
      while (digitalRead(touch7) == HIGH) {}
      return 7;
    }
  }
}

