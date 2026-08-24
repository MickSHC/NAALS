#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN   9
#define SS_PIN    10

MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  while (!Serial); // Wait for serial monitor to stabilize
  
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Force the internal antenna to turn on 
  mfrc522.PCD_WriteRegister(mfrc522.RFCfgReg, 0x7F); 
  
  Serial.println("--- SCANNER ACTIVE ---");
  Serial.println("Hold your card or keychain fob directly against the reader...");
}

void loop() {
  // Look for new cards
  if ( ! mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // Select one of the cards
  if ( ! mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Print the hidden unique ID code!
  Serial.print("FOUND CARD ID CODE: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println("\n-----------------------------");

  // Halt PICC to stop reading the same card repeatedly
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}