
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <TinyGPSPlus.h>

// WiFi details
const char* ssid = "Rahul";
const char* password = "rahul123";

// Telegram details
#define BOT_TOKEN "8674046043:AAHhNlCkVWLMDkJDJS1bPJSE-AcyfSTXp3w"
#define CHAT_ID "8003458509"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// Confirmed pins
#define FRONT_TRIG 5
#define FRONT_ECHO 18
#define BUZZER 23
#define RAIN_SENSOR 34
#define BUTTON 25

// Assumed pins - verify with your wiring
#define DOWN_TRIG 19
#define DOWN_ECHO 21
#define VIBRATION 22

// GPS UART2 pins
#define GPS_RX 16
#define GPS_TX 17

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);

unsigned long lastAlert = 0;
unsigned long lastRainPrint = 0;

bool lastButtonState = HIGH;

const int OBSTACLE_LIMIT = 100;
const int POTHOLE_LIMIT = 35;
const int RAIN_LIMIT = 2000;

float getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 30000);

  if (duration == 0) return -1;

  return duration * 0.0343 / 2;
}

void sendEmergencyAlert() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected!");
    return;
  }

  String message = "EMERGENCY ALERT!\nBlind Stick emergency button pressed.";

  if (gps.location.isValid()) {
    double lat = gps.location.lat();
    double lng = gps.location.lng();

    message += "\nGPS Location:";
    message += "\nhttps://www.google.com/maps?q=";
    message += String(lat, 6);
    message += ",";
    message += String(lng, 6);
  } else {
    message += "\nGPS location not available.";
  }

  bool sent = bot.sendMessage(CHAT_ID, message, "");

  if (sent) {
    Serial.println("Emergency Telegram alert sent!");
  } else {
    Serial.println("Telegram message failed!");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);

  pinMode(DOWN_TRIG, OUTPUT);
  pinMode(DOWN_ECHO, INPUT);

  pinMode(BUZZER, OUTPUT);
  pinMode(VIBRATION, OUTPUT);

  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(RAIN_SENSOR, INPUT);

  digitalWrite(BUZZER, LOW);
  digitalWrite(VIBRATION, LOW);

  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  client.setInsecure();

  Serial.println("\nWiFi connected!");
  Serial.println("Blind Stick Started!");
}

void loop() {

  // Read GPS data
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // Front obstacle detection
  float frontDistance = getDistance(FRONT_TRIG, FRONT_ECHO);

  // Downward pothole detection
  float downDistance = getDistance(DOWN_TRIG, DOWN_ECHO);

  bool obstacle = frontDistance > 0 &&
                  frontDistance < OBSTACLE_LIMIT;

  bool pothole = downDistance > POTHOLE_LIMIT;

  // Rain detection
  int rainValue = analogRead(RAIN_SENSOR);

  if (rainValue < RAIN_LIMIT) {
    if (millis() - lastRainPrint > 5000) {
      Serial.println("Rain detected!");
      lastRainPrint = millis();
    }
  }

  // Alerts
  if (obstacle || pothole) {
    digitalWrite(BUZZER, HIGH);
    digitalWrite(VIBRATION, HIGH);
  } else {
    digitalWrite(BUZZER, LOW);
    digitalWrite(VIBRATION, LOW);
  }

  // Emergency button detection
  bool buttonState = digitalRead(BUTTON);

  if (lastButtonState == HIGH && buttonState == LOW) {
    if (millis() - lastAlert > 3000) {
      sendEmergencyAlert();
      lastAlert = millis();
    }
  }

  lastButtonState = buttonState;

  delay(100);
}
