
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <HardwareSerial.h>
#include <Adafruit_Thermal.h>

// Wi-Fi Credentials
const char* ssid = "realme 5 Pro";
const char* password = "tharoola";

// Server URL (Change IP to your XAMPP PC IP)
const char* serverURL = "http://192.168.23.116/nfc_project/scan.php"; 

// RFID module pins
#define SS_PIN 5
#define RST_PIN 4

// Thermal Printer UART Connection
#define TX_PIN 17  // ESP32 TX1 → Printer RX
#define RX_PIN 16  // Not required, define but leave unconnected

HardwareSerial mySerial(1);
Adafruit_Thermal printer(&mySerial);

// Initialize LCD and RFID
LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 rfid(SS_PIN, RST_PIN);

String lastTagID = ""; // Store last scanned tag ID

void connectToWiFi() {
    Serial.print("Connecting to WiFi...");
    WiFi.begin(ssid, password);
    lcd.init();
    lcd.backlight();
    lcd.print("Connecting WiFi");

    int retryCount = 0;
    while (WiFi.status() != WL_CONNECTED && retryCount < 20) {
        delay(500);
        Serial.print(".");
        retryCount++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi Connected!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
        lcd.clear();
        lcd.print("WiFi Connected");
        delay(2000);
    } else {
        Serial.println("\nWiFi Connection Failed!");
        lcd.clear();
        lcd.print("WiFi Failed");
        delay(2000);
        ESP.restart();
    }
}

void sendToServer(String tagID) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin(serverURL);
        http.addHeader("Content-Type", "application/json");

        String payload = "{\"tagId\":\"" + tagID + "\"}";
        Serial.println("Sending: " + payload);

        int httpResponseCode = http.POST(payload);

        if (httpResponseCode > 0) {
            String response = http.getString();
            Serial.println("Response: " + response);
            handleServerResponse(response);
        } else {
            Serial.print("Error Sending: ");
            Serial.println(httpResponseCode);
            lcd.clear();
            lcd.print("Server Error!");
        }

        http.end();
    } else {
        Serial.println("WiFi Disconnected!");
        lcd.clear();
        lcd.print("WiFi Lost!");
    }
}

void handleServerResponse(String response) {
    if (response.indexOf("Transaction successful") != -1) {
        lcd.clear();
        lcd.print("Transaction OK");
        printReceipt(lastTagID);
    } else if (response.indexOf("Insufficient balance") != -1) {
        lcd.clear();
        lcd.print("Low Balance!");
    } else if (response.indexOf("Student not found") != -1) {
        lcd.clear();
        lcd.print("Not Registered!");
    } else {
        lcd.clear();
        lcd.print("Error Processing!");
    }
    delay(2000);
}

void printReceipt(String tagID) {
    printer.justify('C');
    printer.setSize('M');  
    printer.println("Transaction Approved!");
    printer.println("---------------------");
    printer.println("Tag ID: " + tagID);
    printer.println("Amount Deducted: ₹50");  
    printer.println("---------------------");
    printer.println("Thank You!");
    printer.feed(3);
}

void setup() {
    Serial.begin(115200);
    Wire.begin(21, 22);
    SPI.begin();
    rfid.PCD_Init();
    lcd.init();
    lcd.backlight();

    mySerial.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);
    printer.begin();
    printer.justify('C');
    printer.println("Printer Ready!");
    printer.feed(2);

    connectToWiFi();

    lcd.clear();
    lcd.print("Scan NFC Tag...");
}

void loop() {
    if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
        lcd.clear();
        lcd.print("Tag Not Found");
        delay(1000);
        return;
    }

    String tagID = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
        tagID += String(rfid.uid.uidByte[i], HEX);
    }
    tagID.toUpperCase();
    Serial.println("Tag ID: " + tagID);

    lastTagID = tagID;

    lcd.clear();
    lcd.print("Tag ID:");
    lcd.setCursor(0, 1);
    lcd.print(tagID);

    sendToServer(tagID);

    delay(2000);
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
}
