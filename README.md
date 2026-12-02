# Smart-Energy-Meter-Reading-System

1. Project Title

AI-Based Smart Electricity Meter Reading and Automatic Billing System Using ESP32-CAM

An IoT-based system that captures electricity meter readings using ESP32-CAM, extracts numerical values using AI image processing, and automatically calculates electricity consumption and billing.

2. System Architecture

The system consists of the following modules:

ESP32-CAM: Captures images of the electricity meter display.
Wi-Fi Module: Connects the ESP32-CAM to the internet.
AI Image Processing: Sends captured images to OpenAI GPT-4o for meter reading extraction.
User Input: Accepts the previous meter reading through the Serial Monitor.
Billing Calculation: Calculates consumed units and electricity charges based on predefined KSEB tariff rates.
OLED Display: Displays current reading, previous reading, units consumed, and bill amount.

System Flow:

Meter Image → ESP32-CAM → Wi-Fi → OpenAI GPT-4o → Reading Extraction → Previous Reading Input → Bill Calculation → OLED Display

3. Hardware Required

| Component | Specification |
|:---|:---|
| ESP32-CAM | AI Thinker Module |
| OLED Display | 0.96" SSD1306 (128×64) |
| Push Button | Momentary Push Button |
| Buzzer | Active Buzzer |
| Power Supply | 5V |
| USB-to-TTL | FTDI Programmer |
| Jumper Wires | Connecting Wires |

4. Pin Diagram and Connections

| OLED Pin | ESP32-CAM Pin |
|:---|:---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 15 |
| SCL | GPIO 14 |

| Button Pin | ESP32-CAM Pin |
|:---|:---|
| Terminal 1 | GPIO 13 |
| Terminal 2 | GND |

5. How the System Works

*  Wi-Fi Connection: The ESP32-CAM connects to the configured Wi-Fi network to communicate with the OpenAI API.
*  Image Capture: When the push button is pressed, the camera captures an image of the electricity meter display.
*  AI-Based Reading Extraction: The captured image is converted into Base64 format and sent to OpenAI GPT-4o through an HTTP POST request. The AI extracts the numerical meter reading.
*  Previous Reading Input: The extracted current reading is displayed on the OLED. The user enters the previous meter reading through the Serial Monitor. The # key confirms the input, while * clears it.
*  Unit Calculation: The system calculates electricity consumption by subtracting the previous reading from the current reading.
*  Automatic Billing: The electricity bill is calculated using predefined KSEB tariff rates according to the units consumed.
*  Result Display: Finally, the OLED displays the consumed units and calculated electricity bill.

6. Technologies Used

Embedded Systems,
ESP32-CAM,
Internet of Things (IoT),
Artificial Intelligence (AI),
Image Processing,
OpenAI GPT-4o API,
HTTP Communication,
JSON Data Processing,

7. Final Output


<img width="3024" height="4032" alt="IMG_6174" src="https://github.com/user-attachments/assets/88812ac5-8a3d-4fd5-a9bc-2ba278636558" />


<img width="1206" height="1040" alt="IMG_6840" src="https://github.com/user-attachments/assets/e78ee92c-2a91-4528-8a4a-6fa1c8abdbcd" />





