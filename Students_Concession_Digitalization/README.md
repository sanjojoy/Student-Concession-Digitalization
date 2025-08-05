
# Students Concession Digitalization

This project automates the process of providing bus fare concessions to students using **RFID technology**, an **ESP32 microcontroller**, and a **PHP backend** hosted on **XAMPP**. Each student is issued an RFID tag which, when scanned on the bus, verifies eligibility and processes the concession transaction digitally.

---

## 🎬 Demo

📸 **Project Photo**
![Project Demo Image](media/demo_image1.jpg)

📺 **Project Video**
[Watch Project Demo](media/setup_video.mp4)

---

## 💡 Features

- RFID tag scanning using MFRC522 and ESP32
- Wi-Fi connectivity for server communication
- PHP + MySQL backend to validate student data
- Receipt generation via thermal printer
- LCD screen for real-time feedback
- JSON-based communication with the server

---

## 📁 Project Structure

This repository contains **only the core files** required to run the system.

```
Students_Concession_Digitalization/
├── esp32_code/
│   └── esp32_code.ino            # ESP32 Arduino code
├── php_backend/
│   ├── db.php                    # Database connection
│   ├── index.php                 # Home or status page
│   ├── register.php              # Student registration
│   └── scan.php                  # Handles tag validation & transaction
├── media/
│   ├── demo_image1.jpg           # Photo of the working system
│   ├── setup_video.mp4           # Short demo of the system in action
├── README.md                     # Full project description and setup guide
```

🟨 **Note:** This zip file only includes the backend logic and ESP32 core. UI interfaces, admin panels, or dashboards need to be developed separately.

---

## 🛠️ Requirements

### Hardware:
- ESP32 board
- MFRC522 RFID reader
- Adafruit-compatible thermal printer
- I2C 16x2 LCD display
- Internet-connected Wi-Fi network
- RFID tags

### Software:
- Arduino IDE (with necessary libraries installed)
- XAMPP for local PHP + MySQL backend
- Web browser to access PHP pages (http://localhost)

---

## ⚙️ How It Works

1. **Student Registration**: Use `register.php` to register students and their RFID tag UID.
2. **Scanning**: When a student boards the bus, their RFID tag is scanned by the ESP32.
3. **Validation**: The ESP32 sends the tag UID to `scan.php`, which checks the database.
4. **Transaction**: If valid, the system approves the concession, prints a receipt, and shows confirmation on LCD.

---

## 🚀 How to Run

### PHP + MySQL Setup
1. Install and start XAMPP (Apache + MySQL).
2. Place the `php_backend/` folder inside `htdocs/`.
3. Create a MySQL database and table as required.
4. Update `db.php` with your database credentials.

### ESP32 Setup
1. Open `esp32_code.ino` in Arduino IDE.
2. Install required libraries:
   - MFRC522
   - LiquidCrystal_I2C
   - WiFi
   - HTTPClient
   - Adafruit_Thermal
3. Update Wi-Fi SSID/password and server IP in code.
4. Upload the code to your ESP32 board.

---

## 🧾 Output

- LCD shows scan status (connected, success, errors).
- Receipt prints details (Tag ID and ₹50 deduction).
- Server returns JSON response handled in the ESP32 code.

---

## 📦 Included Files

The zip file `Students_Concession_Digitalization_Core.zip` contains:
- ESP32 code (`esp32_code.ino`)
- Core PHP backend files (`db.php`, `index.php`, `register.php`, `scan.php`)
- Full `README.md` file (this file)

👉 UI panels and dashboards can be built separately as an extension.

---

## 📌 Notes

- This is a functional MVP.
- You can extend it with:
  - Admin dashboard
  - NFC tag enable/disable control
  - Student transaction history
  - Frontend interface with login panel

---

## 🙌 Contribute

Feel free to fork and enhance this project for your own institution or for learning purposes.

---

## 📧 Contact

For queries or suggestions, raise an issue or reach out via GitHub.
