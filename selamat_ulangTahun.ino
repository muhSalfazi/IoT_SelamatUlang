#include <LiquidCrystal_I2C.h>
#include "pitches.h"

// Inisialisasi LCD I2C (16x2)
LiquidCrystal_I2C lcd(0x27, 16, 2); // Ganti 0x27 dengan alamat I2C LCD Anda

// Pin buzzer
#define BUZZER_PIN 13

// Notasi lagu "Selamat Ulang Tahun"
int melody[] = {
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_F4, NOTE_E4,
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_G4, NOTE_F4,
  NOTE_C4, NOTE_C4, NOTE_C5, NOTE_A4, NOTE_F4, NOTE_E4, NOTE_D4,
  NOTE_AS4, NOTE_AS4, NOTE_A4, NOTE_F4, NOTE_G4, NOTE_F4
};

// Durasi masing-masing not (1/4 not)
int noteDurations[] = {
  4, 4, 2, 2, 2, 1,
  4, 4, 2, 2, 2, 1,
  4, 4, 2, 2, 2, 2, 2,
  4, 4, 2, 2, 2, 1
};

// Variabel untuk mengontrol jeda antar loop
unsigned long previousMillis = 0;
const long interval = 3000; // Jeda 3 detik antar lagu

void setup() {
  // Inisialisasi serial
  Serial.begin(115200);
  
  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();
  
  // Tampilkan pesan di LCD
  lcd.setCursor(0, 0);
  lcd.print("Selamat Ulang");
  lcd.setCursor(0, 1);
  lcd.print("Tahun!");
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Mainkan lagu berulang dengan jeda
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    playBirthdaySong();
  }
  
  // Berkedip setiap 500ms
  static unsigned long lastBlink = 0;
  if (currentMillis - lastBlink >= 500) {
    lastBlink = currentMillis;
    lcd.noBacklight();
    delay(100); // Durasi mati singkat
    lcd.backlight();
  }
}

void playBirthdaySong() {
  // Hitung jumlah not
  int numNotes = sizeof(melody) / sizeof(melody[0]);
  
  // Iterasi melalui setiap not
  for (int thisNote = 0; thisNote < numNotes; thisNote++) {
    // Hitung durasi not
    int noteDuration = 1000 / noteDurations[thisNote];
    
    // Mainkan not
    tone(BUZZER_PIN, melody[thisNote], noteDuration);
    
    // Untuk membedakan not, beri jeda kecil
    int pauseBetweenNotes = noteDuration * 1.30;
    delay(pauseBetweenNotes);
    
    // Stop not
    noTone(BUZZER_PIN);
    
    // Periksa jika ada input serial (opsional)
    if (Serial.available()) {
      break; // Keluar dari loop jika ada input
    }
  }
}