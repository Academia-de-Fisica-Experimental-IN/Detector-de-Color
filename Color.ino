#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial mySerial(12, 9);
DFRobotDFPlayerMini myDFPlayer;

const int s0 = 4;
const int s1 = 5;
const int s2 = 6;
const int s3 = 7;
const int out = 8;
int currentVolume = 30; // Volumen inicial predeterminado

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  Serial.begin(9600);

  // Inicializar DFPlayer
  mySerial.begin(9600);
  if (!myDFPlayer.begin(mySerial)) {
    Serial.println(F("Error al inicializar el DFPlayer Mini"));
    while (true); // Detener si hay error
  }
  myDFPlayer.volume(currentVolume);
  Serial.print("Volumen inicial: ");
  Serial.println(currentVolume);

  // Configurar pines de sensor de color
  pinMode(s0, OUTPUT);
  pinMode(s1, OUTPUT);
  pinMode(s2, OUTPUT);
  pinMode(s3, OUTPUT);
  pinMode(out, INPUT);
  digitalWrite(s0, HIGH);
  digitalWrite(s1, HIGH);
}

void loop() {
  // Ajuste de volumen desde Serial
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    int volumen = input.toInt();
    if (volumen >= 0 && volumen <= 30) {
      currentVolume = volumen;
      myDFPlayer.volume(currentVolume);
      Serial.print("Volumen ajustado a: ");
      Serial.println(currentVolume);
      lcd.clear();
      lcd.print("Volumen: ");
      lcd.print(currentVolume);
      delay(1000);
    } else {
      Serial.println("El volumen debe estar entre 0 y 30.");
    }
  }

  // Leer colores con tiempos no bloqueantes
  static unsigned long lastColorCheck = 0;
  if (millis() - lastColorCheck > 100) { // Cada 100 ms
    lastColorCheck = millis();
    int R = getRojo();
    int V = getVerde();
    int A = getAzul();

    Serial.print("Int R: ");
    Serial.print(R);
    Serial.print(" -- Int V: ");
    Serial.print(V);
    Serial.print(" -- Int A: ");
    Serial.println(A);

    // Detectar colores y reproducir sonidos
    detectarColor(R, V, A);
  }
}

void detectarColor(int R, int V, int A) {
  if ((R == 4 || R == 5) && (V == 12 || V == 13) && (A == 9 || A == 10)) {
    reproducirColor("ROJO", 4);
  } else if ((R == 3) && (V == 5 || V == 6) && (A == 4)) {
    reproducirColor("ROSA", 5);
  } else if ((R == 3) && (V == 4) && (A == 6)) {
    reproducirColor("AMARILLO", 9);
  } else if ((R == 4) && (V == 8) && (A == 8)) {
    reproducirColor("NARANJO", 10);
  } else if ((R == 10 || R == 11 || R == 12) && (V == 11 || V == 12) && (A == 7 || A == 8)) {
    reproducirColor("AZUL", 6);
  } else {
    lcd.setCursor(0, 0);
    lcd.print("COLOR NO REG.");
    delay(3000);
    lcd.clear();
  }
}

void reproducirColor(String color, int track) {
  Serial.println("EL COLOR ES " + color);
  lcd.clear();
  lcd.print("COLOR: ");
  lcd.print(color);
  myDFPlayer.play(track);
  delay(3000);
  lcd.clear();
}

int getRojo() {
  digitalWrite(s2, LOW);
  digitalWrite(s3, LOW);
  return pulseIn(out, LOW);
}

int getAzul() {
  digitalWrite(s2, LOW);
  digitalWrite(s3, HIGH);
  return pulseIn(out, LOW);
}

int getVerde() {
  digitalWrite(s2, HIGH);
  digitalWrite(s3, HIGH);
  return pulseIn(out, LOW);
}
