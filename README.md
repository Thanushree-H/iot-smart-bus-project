# Smart BMTC Bus Ticketing System using RFID

## Project Overview
The Smart BMTC Bus Ticketing System is an IoT-based solution that modernizes the traditional bus ticketing process using RFID technology. Instead of cash or UPI payments, passengers use an RFID smart card to pay for their journey. The system is designed to make fare collection faster, reduce manual errors, and improve the overall efficiency of public transportation.

## Components Used
- Arduino Uno
- MFRC522 RFID Reader
- RFID Smart Cards
- 16×2 I2C LCD Display
- Jumper Wires
- USB Cable / Power Supply

## How It Works
1. The conductor enters the passenger's source and destination into the ticketing system.
2. The passenger taps their RFID card on the MFRC522 RFID reader.
3. The Arduino reads the RFID card's unique ID and checks the stored balance.
4. The system calculates the fare based on the selected source and destination.
5. If sufficient balance is available, the fare is deducted automatically from the RFID card.
6. The LCD displays the source, destination, fare deducted, and the remaining balance.
7. If the balance is insufficient, the transaction is declined and an "Insufficient Balance" message is displayed on the LCD.

## Key Features
- RFID-based cashless ticketing
- Automatic fare calculation
- Secure balance verification and deduction
- Real-time journey and payment details on the LCD
- Faster ticket generation with reduced manual errors
- Low-cost and portable IoT solution for public bus transportation

## Tech Stack
- **Microcontroller:** Arduino Uno
- **Language:** C/C++ (Arduino IDE)
- **Communication Protocol:** SPI (RFID), I2C (LCD)

## Future Improvements
- Add cloud/database integration for real-time balance updates
- SMS/app notifications for low balance alerts
- Support for online recharge of RFID cards

## Author
Thanushree H

## Project Overview
![Project Setup](iot_project.jpeg)
