#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// 👉 Users
String uids[] = {
  "5C 23 16 06",
  "1A E1 F1 06"
};

int balances[] = {100, 80};
int users = 2;

// 👉 Stops
String stops[] = {
  "Banashankari",
  "Konankunte",
  "Silk",
  "Kaggalipura",
  "Harohalli"
};

int totalStops = 5;
int farePerStage = 20;

// 👉 Function to read input safely
int readStage() {
  while (true) {
    if (Serial.available() > 0) {
      int val = Serial.parseInt();

      // clear buffer
      while (Serial.available()) Serial.read();

      return val;
    }
  }
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  lcd.init();
  lcd.backlight();

  lcd.print("Bus Ticket Sys");
  delay(2000);
}

void loop() {

  // 🔹 SELECT SOURCE
  Serial.println("\nSelect Source Stage:");
  for(int i=0;i<totalStops;i++){
    Serial.print(i); Serial.print(" -> ");
    Serial.println(stops[i]);
  }

  lcd.clear();
  lcd.print("Enter Source");

  int sourceStage = readStage();

  if(sourceStage < 0 || sourceStage >= totalStops){
    Serial.println("Invalid Source!");
    return;
  }

  Serial.print("Source: ");
  Serial.println(stops[sourceStage]);

  // 🔹 SELECT DESTINATION
  Serial.println("Select Destination Stage:");
  for(int i=0;i<totalStops;i++){
    Serial.print(i); Serial.print(" -> ");
    Serial.println(stops[i]);
  }

  lcd.clear();
  lcd.print("Enter Dest");

  int destStage = readStage();

  if(destStage < 0 || destStage >= totalStops){
    Serial.println("Invalid Destination!");
    return;
  }

  Serial.print("Destination: ");
  Serial.println(stops[destStage]);

  // 🔹 CALCULATE FARE
  int stages = abs(destStage - sourceStage);
  int fare = stages * farePerStage;

  Serial.print("Fare: ");
  Serial.println(fare);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Fare:");
  lcd.print(fare);

  lcd.setCursor(0,1);
  lcd.print("Tap Card");

  // 🔹 WAIT FOR RFID
  while (!mfrc522.PICC_IsNewCardPresent() || 
         !mfrc522.PICC_ReadCardSerial());

  String content = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) content += "0";
    content += String(mfrc522.uid.uidByte[i], HEX);
    if (i != mfrc522.uid.size - 1) content += " ";
  }
  content.toUpperCase();

  Serial.print("UID: ");
  Serial.println(content);

  int index = -1;

  for (int i = 0; i < users; i++) {
    if (content == uids[i]) {
      index = i;
      break;
    }
  }

  lcd.clear();

  // 🔹 PAYMENT PROCESS
  if (index != -1) {

    if (balances[index] >= fare) {

      balances[index] -= fare;

      lcd.setCursor(0,0);
      lcd.print("PAID");

      lcd.setCursor(0,1);
      lcd.print("Bal:");
      lcd.print(balances[index]);

      Serial.println("PAID SUCCESS");
      Serial.print("Remaining Balance: ");
      Serial.println(balances[index]);

    } else {

      lcd.print("Low Balance");
      Serial.println("Low Balance");
    }

  } else {

    lcd.print("Invalid Card");
    Serial.println("Invalid Card");
  }

  // 🔹 STOP RFID
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  delay(3000);

  lcd.clear();
  lcd.print("Next Passenger");

  delay(2000);
}