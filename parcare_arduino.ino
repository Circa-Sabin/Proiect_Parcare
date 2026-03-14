#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Variabile 

int locuri_libere = 7;
int locuri_ocupate = 0;
int locuri_dizabilitati_libere = 2;
int locuri_dizabilitati_ocupate = 0; 

// Obiecte servo
Servo servo1; // Bariera 1 la D8
Servo servo2; // Bariera 2 la D9

// Obiect LCD (adresa 0x27, 16 coloane, 2 rânduri)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pini senzori IR
const int senzor1Pin = 2;
const int senzor2Pin = 5;
const int senzor_dizabilitati = 3;
const int senzor_dizabilitati2 = 4;

// Pini semafor LED
const int LED_ROSU = 13;
const int LED_GALBEN = 11; // nefolosit
const int LED_VERDE = 12;

bool bariera1Ridicata = false;
bool bariera2Ridicata = false;

// Variabile pentru starea anterioară a senzorilor
bool stareAnterioara_DL1 = false;
bool stareAnterioara_DL2 = false;


void setup() {
  // Atașare servo
  servo1.attach(8);
  servo2.attach(9);
  servo1.write(90);
  servo2.write(90);

  // Inițializare pini senzori
  pinMode(senzor1Pin, INPUT_PULLUP);
  pinMode(senzor2Pin, INPUT_PULLUP);
  pinMode(senzor_dizabilitati, INPUT_PULLUP);
  pinMode(senzor_dizabilitati2, INPUT_PULLUP);

   // Inițializare pini LED semafor
  pinMode(LED_ROSU, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_GALBEN, OUTPUT);
  digitalWrite(LED_GALBEN, LOW); // nefolosit

  // Inițializare LCD
lcd.init();
lcd.backlight();
actualizeazaDisplay(); // Mutat afisarea completă în funcția actualizeazaDisplay
}

// Funcție de control semafor
void seteazaSemafor(bool parcarePlina) {
  if (parcarePlina) {
    digitalWrite(LED_ROSU, HIGH);
    digitalWrite(LED_VERDE, LOW);
  } else {
    digitalWrite(LED_ROSU, LOW);
    digitalWrite(LED_VERDE, HIGH);
  }
  digitalWrite(LED_GALBEN, LOW); // rămâne mereu stins
}

// Afișare valori pe LCD și actualizare semafor

// Afișare valori pe ambele rânduri
void actualizeazaDisplay() {
  lcd.clear();

 bool plina = (locuri_libere == 0 && locuri_dizabilitati_libere == 0);

  if (plina) {
    lcd.setCursor(0, 0);
    lcd.print("   PARK FULL");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("   POLI PARK");
  }

  seteazaSemafor(plina); // Semafor ON/OFF în funcție de starea parcării

  lcd.setCursor(0, 1);
  lcd.print("L:");
  lcd.print(locuri_libere);
  lcd.print(" O:");
  lcd.print(locuri_ocupate);
  lcd.print(" D:");
  lcd.print(locuri_dizabilitati_libere);
  lcd.print(" DO:");
  lcd.print(locuri_dizabilitati_ocupate);
}

// Funcții pentru motorul 1 (D8)
void ridicaBariera1() {
  servo1.write(120);  // în sus
  delay(600);        // timp mărit pentru ridicare
  servo1.write(90);

 

  bariera1Ridicata = true;

  delay(3000);
}

void coboaraBariera1() {
  servo1.write(60);   // în jos
  delay(550);         // timp redus pentru coborâre
  servo1.write(90);



  bariera1Ridicata = false;
}

// Funcții pentru motorul 2 (D9)
void ridicaBariera2() {
  servo2.write(120);
  delay(600);
  servo2.write(90);



  bariera2Ridicata = true;

  delay(3000);
}

void coboaraBariera2() {
  servo2.write(60);
  delay(550);
  servo2.write(90);



  bariera2Ridicata = false;
}

void loop() {
  bool detectie1 = digitalRead(senzor1Pin) == LOW;
  bool detectie2 = digitalRead(senzor2Pin) == LOW;
  bool DL1_activ = digitalRead(senzor_dizabilitati) == LOW;
  bool DL2_activ = digitalRead(senzor_dizabilitati2) == LOW;

  //logica bariera 1

  if (detectie1 && !bariera1Ridicata) {
    if(locuri_libere > 0 || locuri_dizabilitati_libere > 0){
      
      ridicaBariera1();
      
      if(locuri_libere > 0)
      {
        locuri_libere--;
        locuri_ocupate++;
      }
      actualizeazaDisplay();
    }
    
    
    
  }
  else if (!detectie1 && bariera1Ridicata) {
    coboaraBariera1();
  }

  if (detectie2 && !bariera2Ridicata) {
    ridicaBariera2();
    if(locuri_ocupate > 0)
    {
      locuri_libere++;
      locuri_ocupate--;
    }
    actualizeazaDisplay();
  }
  else if (!detectie2 && bariera2Ridicata) {
    coboaraBariera2();
  }

   // Verificare senzor dizabilitati 1
  if (DL1_activ && !stareAnterioara_DL1) {
    if (locuri_dizabilitati_libere > 0) {
      locuri_dizabilitati_libere--;
      locuri_dizabilitati_ocupate++;

      actualizeazaDisplay();
    }
  } else if (!DL1_activ && stareAnterioara_DL1) {
    if (locuri_dizabilitati_ocupate > 0) {
      locuri_dizabilitati_libere++;
      locuri_dizabilitati_ocupate--;
      actualizeazaDisplay();
    }
  }
  stareAnterioara_DL1 = DL1_activ;

  // Verificare senzor dizabilitati 2
  if (DL2_activ && !stareAnterioara_DL2) {
    if (locuri_dizabilitati_libere > 0) {
      locuri_dizabilitati_libere--;
      locuri_dizabilitati_ocupate++;

      actualizeazaDisplay();
    }
  } else if (!DL2_activ && stareAnterioara_DL2) {
    if (locuri_dizabilitati_ocupate > 0) {
      locuri_dizabilitati_libere++;
      locuri_dizabilitati_ocupate--;

      actualizeazaDisplay();
    }
  }
  stareAnterioara_DL2=DL2_activ;
}
