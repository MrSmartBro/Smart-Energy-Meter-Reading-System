#include <WiFi.h>
#include <HTTPClient.h>
#include <Base64.h>
#include "esp_camera.h"
#include <Adafruit_GFX.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <ArduinoJson.h>

const char* ssid = "abhi";
const char* password = "abhi2004";

const String apiKey = "";

int currentReading = 0;
int previousReading = 0;
int unitsUsed = 0;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_SCL 14
#define OLED_SDA 15
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define PWDN_GPIO_NUM 32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM 0
#define SIOD_GPIO_NUM 26
#define SIOC_GPIO_NUM 27
#define Y9_GPIO_NUM 35
#define Y8_GPIO_NUM 34
#define Y7_GPIO_NUM 39
#define Y6_GPIO_NUM 36
#define Y5_GPIO_NUM 21
#define Y4_GPIO_NUM 19
#define Y3_GPIO_NUM 18
#define Y2_GPIO_NUM 5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM 23
#define PCLK_GPIO_NUM 22

#define BUTTON_PIN 13
#define BUZZER_PIN 2

String previousInput = "";
bool waitingForPrevious = false;

void displayCenteredText(const String& text, int textSize = 1) {
  display.clearDisplay();
  display.setTextSize(textSize);
  display.setTextColor(SSD1306_WHITE);

  int maxLineLength = 16;
  String lineBuffer = "";
  String wordBuffer = "";
  int16_t x1, y1;
  uint16_t textWidth, textHeight;

  display.getTextBounds("A", 0, 0, &x1, &y1, &textWidth, &textHeight);
  int lineHeight = textHeight + 2;

  int lineCount = 0;
  for (size_t i = 0; i <= text.length(); i++) {
    char c = text.charAt(i);
    if (c == ' ' || c == '\n' || c == '\0') {
      if (lineBuffer.length() + wordBuffer.length() > maxLineLength) {
        lineCount++;
        lineBuffer = wordBuffer;
      } else {
        lineBuffer += (lineBuffer.isEmpty() ? "" : " ") + wordBuffer;
      }
      wordBuffer = "";

      if (c == '\n') {
        lineCount++;
        lineBuffer = "";
      }
    } else {
      wordBuffer += c;
    }
  }
  if (!lineBuffer.isEmpty()) lineCount++;

  int totalTextHeight = lineCount * lineHeight;
  int yOffset = (SCREEN_HEIGHT - totalTextHeight) / 2;

  int yPos = yOffset;
  lineBuffer = "";
  wordBuffer = "";
  for (size_t i = 0; i <= text.length(); i++) {
    char c = text.charAt(i);
    if (c == ' ' || c == '\n' || c == '\0') {
      if (lineBuffer.length() + wordBuffer.length() > maxLineLength) {
        display.setCursor((SCREEN_WIDTH - lineBuffer.length() * textWidth) / 2, yPos);
        display.print(lineBuffer);
        yPos += lineHeight;
        lineBuffer = wordBuffer;
      } else {
        lineBuffer += (lineBuffer.isEmpty() ? "" : " ") + wordBuffer;
      }
      wordBuffer = "";

      if (c == '\n' || c == '\0') {
        display.setCursor((SCREEN_WIDTH - lineBuffer.length() * textWidth) / 2, yPos);
        display.print(lineBuffer);
        yPos += lineHeight;
        lineBuffer = "";
      }
    } else {
      wordBuffer += c;
    }
  }

  display.display();
}

String encodeImageToBase64(const uint8_t* imageData, size_t imageSize) {
  return base64::encode(imageData, imageSize);
}

float calculateTNEBBill(int units) {

  float bill = 0;

  if (units <= 100) {
    bill = 0;
  }

  else if (units <= 200) {
    bill = (units - 100) * 2.35;
  }

  else if (units <= 400) {
    bill = (100 * 2.35) + (units - 200) * 4.70;
  }

  else if (units <= 500) {
    bill = (100 * 2.35) + (200 * 4.70) + (units - 400) * 6.30;
  }

  else if (units <= 600) {
    bill = (100 * 2.35) + (200 * 4.70) + (100 * 6.30) + (units - 500) * 8.40;
  }

  else if (units <= 800) {
    bill = (100 * 2.35) + (200 * 4.70) + (100 * 6.30) + (100 * 8.40) + (units - 600) * 9.45;
  }

  else if (units <= 1000) {
    bill = (100 * 2.35) + (200 * 4.70) + (100 * 6.30) + (100 * 8.40) + (200 * 9.45) + (units - 800) * 10.50;
  }

  else {
    bill = (100 * 2.35) + (200 * 4.70) + (100 * 6.30) + (100 * 8.40) + (200 * 9.45) + (200 * 10.50) + (units - 1000) * 11.55;
  }

  return bill;
}

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;)
      ;
  }

  displayCenteredText("METER READING\n",1.5);
  delay(3000);

  displayCenteredText("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  displayCenteredText("WiFi Connected!");
  Serial.println("WiFi Connected");
  delay(2000);

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_QVGA;
  config.jpeg_quality = 10;
  config.fb_count = 1;

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed");
    displayCenteredText("Camera Init Failed");
    return;
  }

  displayCenteredText("Camera Initialized",1.5);
  Serial.println("Camera Initialized");
  delay(2000);

  displayCenteredText("Press button to capture",1.5);
  Serial.println("Press button to capture");
}

void captureAndAnalyzeImage() {
  Serial.println("Capturing image...");

  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Camera capture failed");
    displayCenteredText("Capture Failed");
    return;
  }

  esp_camera_fb_return(fb);

  fb = esp_camera_fb_get();

  if (!fb) {
    Serial.println("Camera capture failed");
    displayCenteredText("Capture Failed");
    return;
  }

  Serial.println("Image captured");
  String base64Image = encodeImageToBase64(fb->buf, fb->len);

  beep();
  esp_camera_fb_return(fb);

  if (base64Image.isEmpty()) {
    Serial.println("Failed to encode the image!");
    displayCenteredText("Encode Failed");
    return;
  }
  AnalyzeImage(base64Image);
}

void AnalyzeImage(const String& base64Image) {
  Serial.println("Sending image for analysis...");
  displayCenteredText("Processing...");

  String result;

  String url = "data:image/jpeg;base64," + base64Image;

  DynamicJsonDocument doc(4096);
  doc["model"] = "gpt-4o";
  JsonArray messages = doc.createNestedArray("messages");
  JsonObject message = messages.createNestedObject();
  message["role"] = "user";
  JsonArray content = message.createNestedArray("content");
  JsonObject textContent = content.createNestedObject();
  textContent["type"] = "text";
  textContent["text"] = "Extract only the electricity meter reading from the image.Return only the numeric value shown on the digital display (kWh reading).Do not include any other text, labels, or explanations. Output format: <number>";

  JsonObject imageContent = content.createNestedObject();
  imageContent["type"] = "image_url";
  JsonObject imageUrlObject = imageContent.createNestedObject("image_url");
  imageUrlObject["url"] = url;
  imageContent["image_url"]["detail"] = "auto";

  doc["max_tokens"] = 50;

  String jsonPayload;
  serializeJson(doc, jsonPayload);

  if (sendPostRequest(jsonPayload, result)) {

    DynamicJsonDocument responseDoc(4096);
    deserializeJson(responseDoc, result);

    String responseContent = responseDoc["choices"][0]["message"]["content"].as<String>();

    currentReading = responseContent.toInt();

    Serial.println("================================");
    Serial.println("Meter Reading Captured");
    Serial.print("Current Reading: ");
    Serial.println(currentReading);
    Serial.println("================================");

    displayCenteredText("Current Reading", 1);
    delay(1500);

    displayCenteredText(String(currentReading), 3);  // 👈 BIG NUMBER
    delay(3000);

    Serial.println("Enter Previous Reading:");
    displayCenteredText("Enter Previous\nReading in Serial");

    previousInput = "";
    waitingForPrevious = true;

    displayCenteredText("Enter Previous\nReading");

    Serial.println("Waiting for keypad input...");

    Serial.print("Previous Reading: ");
    Serial.println(previousReading);

  } else {
    Serial.print("Request Failed");
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("API Error");
    display.display();
  }
}

bool sendPostRequest(const String& payload, String& result) {
  HTTPClient http;
  http.begin("https://api.openai.com/v1/chat/completions");

  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", "Bearer " + apiKey);
  http.setTimeout(20000);

  int httpResponseCode = http.POST(payload);

  if (httpResponseCode > 0) {
    result = http.getString();
    http.end();
    return true;
  } else {
    result = "HTTP request failed, response code: " + String(httpResponseCode);
    http.end();
    return false;
  }
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    Serial.println("Button pressed! Capturing image...");
    displayCenteredText("Capturing...");
    captureAndAnalyzeImage();
    delay(1000);
  }

  // 🔥 HANDLE NUMPAD INPUT HERE
  while (Serial.available()) {
    char c = Serial.read();

    if (waitingForPrevious) {

      // number input
      if (c >= '0' && c <= '9') {
        previousInput += c;
        displayCenteredText("Prev:\n" + previousInput);
      }

      // ENTER key
      else if (c == '#') {
        previousReading = previousInput.toInt();
        waitingForPrevious = false;

        Serial.print("Previous Reading Set: ");
        Serial.println(previousReading);

        displayCenteredText("Saved:\n" + String(previousReading),2);
        delay(2000);

        // ✅ NOW calculate AFTER input
        unitsUsed = currentReading - previousReading;

        float billAmount = calculateTNEBBill(unitsUsed);

        Serial.println("================================");
        Serial.print("Current Reading: ");
        Serial.print(currentReading);
        Serial.println(" kWh");

        Serial.print("Previous Reading: ");
        Serial.print(previousReading);
        Serial.println(" kWh");

        Serial.print("Units Used: ");
        Serial.print(unitsUsed);
        Serial.println(" kWh");

        Serial.print("Bill Amount: Rs ");
        Serial.println(billAmount);
        Serial.println("================================");

        displayCenteredText("Units:" + String(unitsUsed), 2);
        delay(2000);

        displayCenteredText("Rs:" + String(billAmount), 2);  // 👈 BIG BILL
        delay(10000);

        displayCenteredText("Press button to capture");
      }

      // CLEAR key
      else if (c == '*') {
        previousInput = "";
        displayCenteredText("Cleared");
      }
    }
  }
}
void beep() {
  digitalWrite(2, HIGH);
  delay(300);
  digitalWrite(2, LOW);
}