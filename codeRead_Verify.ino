#include <avr/wdt.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define RST_PIN   9
#define SS_PIN    10

MFRC522 mfrc522(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- EDIT YOUR CARD 1 CUSTOM PHRASES HERE ---
String line1Phrase = "Access Granted! ";
String line2Phrase = "Welcome Boss!   ";

void setup() {
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Force the antenna gain higher for better detection consistency
  mfrc522.PCD_WriteRegister(mfrc522.RFCfgReg, 0x7F); 
  
  lcd.init();
  lcd.backlight();
  showIdleScreen();
}

void loop() {
  // Reset loop if no new card is present
  if ( ! mfrc522.PICC_IsNewCardPresent()) return;
  if ( ! mfrc522.PICC_ReadCardSerial()) return;

  // ========================================================
  // CARD 1: KNOWN PHYSICAL CARD (UID: 4A 34 F3 06)
  // ========================================================
  if (mfrc522.uid.uidByte[0] == 0x4A && 
      mfrc522.uid.uidByte[1] == 0x34 && 
      mfrc522.uid.uidByte[2] == 0xF3 && 
      mfrc522.uid.uidByte[3] == 0x06) {
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(line1Phrase);
    lcd.setCursor(0, 1);
    lcd.print(line2Phrase);
    
    delay(4000); // Display message for 4 seconds
    showIdleScreen();
    
  } 
  // ========================================================
  // CARD 2: PLACEHOLDER SLOT
  // (Change 0x11, 0x22, 0x33, 0x44 to your next scanned UID)
  // ========================================================
  else if (mfrc522.uid.uidByte[0] == 0x11 && 
           mfrc522.uid.uidByte[1] == 0x22 && 
           mfrc522.uid.uidByte[2] == 0x33 && 
           mfrc522.uid.uidByte[3] == 0x44) {
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Second Card!    "); // Change this phrase
    lcd.setCursor(0, 1);
    lcd.print("Hello User 2    "); // Change this phrase
    
    delay(4000); 
    showIdleScreen();
    
  }
  // ========================================================
  // CARD 3: PLACEHOLDER SLOT (OR ANDROID PHONE)
  // (Change 0x55, 0x66, 0x77, 0x88 to your phone/third tag UID)
  // ========================================================
  else if (mfrc522.uid.uidByte[0] == 0x55 && 
           mfrc522.uid.uidByte[1] == 0x66 && 
           mfrc522.uid.uidByte[2] == 0x77 && 
           mfrc522.uid.uidByte[3] == 0x88) {
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Phone Detected! "); // Change this phrase
    lcd.setCursor(0, 1);
    lcd.print("Sync Successful "); // Change this phrase
    
    delay(4000); 
    showIdleScreen();
    
  }
  // ========================================================
  // CATCH-ALL: UNKNOWN DEVICE SCANNED
  // ========================================================
  else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Unknown Card!   ");
    lcd.setCursor(0, 1);
    lcd.print("Access Denied   ");
    
    delay(2000); // Display warning for 2 seconds
    showIdleScreen();
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

void showIdleScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scanner Ready...");
  lcd.setCursor(0, 1);
  lcd.print("Tap Card Here   ");
}
