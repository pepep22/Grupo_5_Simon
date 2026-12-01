#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Encoder.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Encoder miEncoder(2, 18);
const int pinBotonEncoder = 17;

int touch1 = 3;
int touch2 = 5;
int touch3 = 9;
int touch4 = 4;
int touch5 = 14;
int touch6 = 47;
int touch7 = 19;

int BUZZ = 16;

int leds[7] = {28, 29, 30, 31, 32, 33, 34};

int secuencia[100];
int nivel = 1;
int respuesta;
int i;
int puntos = 0;

int dificultad = 0;
int tiempoEncendido = 500;
int tiempoApagado = 300;
unsigned long limiteTiempo = 0;
bool modoAlReves = false;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(pinBotonEncoder, INPUT_PULLUP);

  pinMode(touch1, INPUT);
  pinMode(touch2, INPUT);
  pinMode(touch3, INPUT);
  pinMode(touch4, INPUT);
  pinMode(touch5, INPUT);
  pinMode(touch6, INPUT);
  pinMode(touch7, INPUT);

  pinMode(BUZZ, OUTPUT);

  for (int j = 0; j < 7; j++) {
    pinMode(leds[j], OUTPUT);
  }

  randomSeed(analogRead(A0));

  seleccionarDificultad();
  secuencia[0] = random(1, 8);
}

void loop() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Nivel: ");
  lcd.print(nivel);
  lcd.setCursor(0, 1);
  lcd.print("Puntos: ");
  lcd.print(puntos);
  delay(800);

  for (i = 0; i < nivel; i++) {
    prenderLed(secuencia[i]);
    delay(tiempoEncendido);
    apagarLeds();
    delay(tiempoApagado);
  }

  for (i = 0; i < nivel; i++) {
    int indiceEsperado = modoAlReves ? (nivel - 1 - i) : i;

    respuesta = esperarSensor();

    if (respuesta == -1 || respuesta != secuencia[indiceEsperado]) {
      puntos = 0;
      nivel = 1;

      lcd.clear();
      lcd.setCursor(0, 0);
      if (respuesta == -1) {
        lcd.print("Tiempo agotado!");
      } else {
        lcd.print("Patron incorrecto");
      }
      lcd.setCursor(0, 1);
      lcd.print("Perdiste puntos");

      melody2();
      delay(2000);

      seleccionarDificultad();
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
  delay(1500);

  if (nivel < 100) {
    nivel++;
    secuencia[nivel - 1] = random(1, 8);
  } else {
    lcd.clear();
    lcd.print("Juego completado");
    lcd.setCursor(0, 1);
    lcd.print("Total: ");
    lcd.print(puntos);

    delay(3000);

    nivel = 1;
    puntos = 0;
    seleccionarDificultad();
    secuencia[0] = random(1, 8);
  }
}

void seleccionarDificultad() {
  miEncoder.write(dificultad * 4);
  int seleccionAnterior = -1;

  while (true) {
    long lectura = miEncoder.read() / 4;
    dificultad = ((lectura % 4) + 4) % 4;

    if (dificultad != seleccionAnterior) {
      seleccionAnterior = dificultad;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Elige Dificultad");
      lcd.setCursor(0, 1);

      if (dificultad == 0) lcd.print("> 1. Normal");
      if (dificultad == 1) lcd.print("> 2. Rapido");
      if (dificultad == 2) lcd.print("> 3. Con Tiempo");
      if (dificultad == 3) lcd.print("> 4. Al Reves");
    }

    if (digitalRead(pinBotonEncoder) == LOW) {
      delay(50);
      if (digitalRead(pinBotonEncoder) == LOW) {
        while (digitalRead(pinBotonEncoder) == LOW) {}
        configurarParametros(dificultad);

        lcd.clear();
        lcd.print("Preparado...");
        tone(BUZZ, 800, 150);
        delay(1000);
        return;
      }
    }
  }
}

void configurarParametros(int modo) {
  if (modo == 0) {
    tiempoEncendido = 500;
    tiempoApagado = 300;
    limiteTiempo = 0;
    modoAlReves = false;
  } else if (modo == 1) {
    tiempoEncendido = 200;
    tiempoApagado = 120;
    limiteTiempo = 0;
    modoAlReves = false;
  } else if (modo == 2) {
    tiempoEncendido = 450;
    tiempoApagado = 250;
    limiteTiempo = 3000;
    modoAlReves = false;
  } else if (modo == 3) {
    tiempoEncendido = 500;
    tiempoApagado = 300;
    limiteTiempo = 0;
    modoAlReves = true;
  }
}

void prenderLed(int numero) {
  apagarLeds();
  if (numero >= 1 && numero <= 7) {
    digitalWrite(leds[numero - 1], HIGH);
  }
}

void apagarLeds() {
  for (int j = 0; j < 7; j++) {
    digitalWrite(leds[j], LOW);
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
  unsigned long tiempoInicio = millis();
  int sensores[7] = {touch1, touch2, touch3, touch4, touch5, touch6, touch7};

  while (true) {
    if (limiteTiempo > 0 && (millis() - tiempoInicio > limiteTiempo)) {
      return -1;
    }

    for (int s = 0; s < 7; s++) {
      if (digitalRead(sensores[s]) == HIGH) {
        prenderLed(s + 1);
        delay(250);
        apagarLeds();
        while (digitalRead(sensores[s]) == HIGH) {}
        return s + 1;
      }
    }
  }
}
