#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Define push buttons
#define BTN_STAR   27
#define BTN_SLASH  14
#define BTN_SPACE  12
#define BTN_ENTER  13
#define BTN_MODE   26

// Inbuilt LED pin
#define LED_PIN 2   // Onboard LED on most ESP32 boards

// Message and mode
String message = "";
bool isSender = true;
unsigned long lastDebounce = 0;
const unsigned long debounceDelay = 300;

// 🟩 Peer MAC address (Device B)
uint8_t peerAddress[] = {0x00, 0x70, 0x07, 0x25, 0xA1, 0x24};

// Data structure for ESP-NOW
typedef struct struct_message {
  char text[50];
} struct_message;

struct_message incomingMessage;
struct_message outgoingMessage;

// Timer variables for LED control
bool ledActive = false;
unsigned long ledOnTime = 0;

// --- OLED Display Update Function ---
void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Display current mode
  display.setCursor(0, 0);
  display.print("Mode: ");
  display.println(isSender ? "Sender" : "Receiver");

  // Display message status
  if (isSender) {
    display.setCursor(0, 16);
    display.print("Typing: ");
    display.println(message);
  } else {
    display.setCursor(0, 16);
    display.println("Last Received:");
    display.setCursor(0, 28);
    display.println(incomingMessage.text);
  }

  display.display();
}

// --- Callbacks ---
void onDataSent(const esp_now_send_info_t *info, esp_now_send_status_t status) {
  Serial.print("📤 Message Sent: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success " : "Failed ");

  display.setCursor(0, 48);
  display.println(status == ESP_NOW_SEND_SUCCESS ? "Sent: Success " : "Sent: Failed ");
  display.display();
}

void onDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  memcpy(&incomingMessage, incomingData, sizeof(incomingMessage));
  Serial.print("\n📩 Received: ");
  Serial.println(incomingMessage.text);
  updateDisplay();  // Refresh OLED

  // Turn on LED for 10 seconds when a message is received
  digitalWrite(LED_PIN, HIGH);
  ledActive = true;
  ledOnTime = millis();
}

// --- ESP-NOW setup ---
void initESPNow() {
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW ❌");
    return;
  }

  esp_now_register_send_cb(onDataSent);
  esp_now_register_recv_cb(onDataRecv);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, peerAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
}

void setup() {
  Serial.begin(115200);

  // Initialize buttons
  pinMode(BTN_STAR, INPUT_PULLUP);
  pinMode(BTN_SLASH, INPUT_PULLUP);
  pinMode(BTN_SPACE, INPUT_PULLUP);
  pinMode(BTN_ENTER, INPUT_PULLUP);
  pinMode(BTN_MODE, INPUT_PULLUP);

  // Initialize LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Blink LED for 3 seconds on startup
  for (int i = 0; i < 6; i++) {  // 6 blinks (3 seconds)
    digitalWrite(LED_PIN, HIGH);
    delay(250);
    digitalWrite(LED_PIN, LOW);
    delay(250);
  }

  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("❌ OLED initialization failed!");
    while (true);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 25);
  display.println("Initializing...");
  display.display();

  Serial.println("\nInitializing ESP-NOW...");
  initESPNow();

  Serial.println("Device A Ready ✅");
  Serial.println("Press MODE to toggle Sender/Receiver");

  delay(1000);
  updateDisplay();
}

void loop() {
  // Handle LED timeout after message receive
  if (ledActive && (millis() - ledOnTime > 10000)) {  // 10 seconds elapsed
    digitalWrite(LED_PIN, LOW);
    ledActive = false;
  }

  if (millis() - lastDebounce > debounceDelay) {
    if (digitalRead(BTN_MODE) == LOW) {
      isSender = !isSender;
      Serial.print("\n🔄 Mode switched to: ");
      Serial.println(isSender ? "Sender" : "Receiver");
      updateDisplay();
      lastDebounce = millis();
    }
  }

  if (isSender) {
    if (digitalRead(BTN_STAR) == LOW)  { message += "*"; Serial.print(message); delay(200); updateDisplay(); }
    if (digitalRead(BTN_SLASH) == LOW) { message += "/"; Serial.print(message); delay(200); updateDisplay(); }
    if (digitalRead(BTN_SPACE) == LOW) { message += " "; Serial.print(message); delay(200); updateDisplay(); }

    if (digitalRead(BTN_ENTER) == LOW && message.length() > 0) {
      message.toCharArray(outgoingMessage.text, 50);
      esp_err_t result = esp_now_send(peerAddress, (uint8_t*)&outgoingMessage, sizeof(outgoingMessage));
      Serial.println(result == ESP_OK ? "\n✅ Message sent successfully!" : "\n❌ Error sending message!");
      display.setCursor(0, 48);
      display.println(result == ESP_OK ? "Sent " : "Send Failed ");
      display.display();
      message = "";
      delay(600);
      updateDisplay();
    }
  }
}
