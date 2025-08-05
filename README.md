
⚠️ **Note:** The UI components and demo video are not included due to size limitations. They should be added manually for a complete frontend interface.

---

## 💡 Project Description

This system allows bus conductors to scan students' NFC cards using an ESP32 module. Once scanned, it sends data to a PHP backend which validates the card, retrieves the student’s details, and confirms their concession eligibility.

---

## 🛠️ Setup Instructions

### 📌 Prerequisites:
- XAMPP or any local Apache + MySQL server
- ESP32 board
- RC522 NFC reader module

### ⚙️ Steps:
1. Start Apache and MySQL from XAMPP Control Panel.
2. Import the `student_database.sql` into phpMyAdmin to create the database.
3. Place the `register.php` and `scan.php` inside `htdocs/` folder of XAMPP.
4. Flash the `esp32_firmware` code into ESP32 using Arduino IDE or PlatformIO.
5. Make sure ESP32 and PC (with XAMPP) are on the same network.
6. Modify IP address in ESP32 code to match your XAMPP host IP.

---

## 📸 Preview

![Hardware Setup](https://github.com/sanjojoy/Student-Concession-Digitalization/blob/main/Students_Concession_Digitalization/Media/hardware%20of%20the%20prototype.jpg)

---

## 📽️ Demo Video

Due to GitHub file size restrictions, the demo video is not uploaded here. You can watch the working demo at:

**[🎥 Watch Demo Video](https://drive.google.com/file/d/1CtU845tA97LOX6l8mVJuJlVAGpVe0W52/view?usp=drive_link)**

---

## 📄 License

This project is licensed under the terms of the license specified in the LICENSE file of this repository.

---

## 🙋‍♂️ Contribution

This project was developed as a student prototype and may help others as a reference for NFC-based IoT systems.

Feel free to fork, star ⭐, or suggest improvements!
