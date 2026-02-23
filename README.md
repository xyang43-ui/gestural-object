# Gestural Object: Ambient Light Response System

**Gestural Object** is an interactive kinetic installation built with an **Arduino Nano ESP32**. It translates environmental light intensity into real-time mechanical gestures. Using high-frequency manual PWM signaling, the system maps the ambient light gradient (0-4095) directly to a servo motor's angular position (90°-180°), creating a lifelike, responsive movement.

---

## 📽️ Project Documentation

### Project Demo Video
![Gestural Object Demo](./demo-video.mp4)
*Real-time high-frequency response to ambient light changes.*

### Photo Gallery
| ![Setup 1](./photo1.jpg) | ![Setup 2](./photo2.jpg) |
| :---: | :---: |
| *Hardware Configuration* | *Final Build Context* |

---

## 🛠️ Hardware Specification

### Components
- **Microcontroller:** Arduino Nano ESP32 (ESP32-S3)
- **Sensor:** LM393 Photosensitive Resistance Sensor Module (Analog Output)
- **Actuator:** SG90 / MG996R Servo Motor
- **Power:** 7.2V 900mAh External Battery (Common Ground with MCU)

### Wiring Logic
| Component | Pin (Module) | Arduino Pin | Note |
| :--- | :--- | :--- | :--- |
| **LM393 Sensor** | AO (Analog) | **A0** | Real-time intensity reading |
| **Servo Motor** | Signal (Yellow) | **D3** | High-frequency manual PWM |
| **Power Supply** | Battery (-) | **GND** | **CRITICAL: Shared Ground** |
| **Power Supply** | Battery (+) | **Servo VCC** | Independent High Current |

---

## ⚡ Technical Highlights
- **Real-time Mapping:** Uses `analogRead` (A0) to capture 4096 levels of light, mapped to 90-180 degree rotation.
- **Manual PWM Control:** Bypasses software timer conflicts to achieve direct hardware drive at 50Hz.
- **High-Frequency Sampling:** Zero-delay logic allows the motor to "twitch" and follow light movement instantly.

---

## 🚀 Deployment

1. **Setup:** Connect components as per the wiring table. Ensure the battery ground is connected to the Arduino GND.
2. **Calibration:** Use a screwdriver to adjust the potentiometer on the LM393 to match your environment's brightness.
3. **Software:** 
   - Open `Gestural-Object.ino` in Arduino IDE.
   - Configure Board: `Arduino Nano ESP32`.
   - Set Pin Numbering: `Tools -> Pin Numbering -> By Arduino pin labels`.
4. **Upload:** Flash and interact with a flashlight or hand shadow.

---
*Developed by Gemini CLI*
