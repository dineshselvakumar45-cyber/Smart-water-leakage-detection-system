
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// WiFi details
const char* WIFI_SSID = "";
const char* WIFI_PASSWORD = "";

// Supabase details
const char* SUPABASE_URL =
""
const char* SUPABASE_ANON_KEY = "";

// Ward number
#define WARD_NUMBER 1

// Sensor pins
#define INPUT_SENSOR 26
#define OUTPUT_SENSOR 27

// Buzzer pin
#define BUZZER 18

// Settings
#define CALIBRATION_FACTOR 7.5
#define LEAKAGE_THRESHOLD 1.5

// Pulse counters
volatile unsigned long inputPulses = 0;
volatile unsigned long outputPulses = 0;

// Flow readings
float inputFlow = 0;
float outputFlow = 0;
float flowDifference = 0;

bool leakage = false;

// Timing
unsigned long previousTime = 0;
unsigned long previousUploadTime = 0;
unsigned long previousWiFiAttempt = 0;

const unsigned long READING_INTERVAL = 1000;
const unsigned long UPLOAD_INTERVAL = 5000;

// Input sensor interrupt
void IRAM_ATTR countInputPulse() {
  inputPulses++;
}

// Output sensor interrupt
void IRAM_ATTR countOutputPulse() {
  outputPulses++;
}

// Connect WiFi
void connectWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println("WiFi Connection Failed");
  }
}

// Upload readings to Supabase
void uploadReadings() {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Upload skipped: WiFi disconnected");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient https;

  if (!https.begin(client, SUPABASE_URL)) {
    Serial.println("HTTPS connection failed");
    return;
  }

  https.addHeader("Content-Type", "application/json");
  https.addHeader("apikey", SUPABASE_ANON_KEY);
  https.addHeader("Authorization",
                  String("Bearer ") + SUPABASE_ANON_KEY);
  https.addHeader("Prefer", "return=minimal");

  String payload = "{";

  payload += "\"ward_number\":" + String(WARD_NUMBER) + ",";
  payload += "\"input_flow_lpm\":" + String(inputFlow, 2) + ",";
  payload += "\"output_flow_lpm\":" + String(outputFlow, 2) + ",";
  payload += "\"difference_lpm\":" + String(flowDifference, 2) + ",";
  payload += "\"leakage\":";
  payload += (leakage ? "true" : "false");

  payload += "}";

  Serial.println();
  Serial.println("Uploading to Supabase...");
  Serial.println(payload);

  int httpResponseCode = https.POST(payload);

  Serial.print("Supabase HTTP Response: ");
  Serial.println(httpResponseCode);

  if (httpResponseCode == 201 ||
      httpResponseCode == 200 ||
      httpResponseCode == 204) {

    Serial.println("Reading uploaded successfully!");

  } else {

    Serial.println("Upload failed");

    if (httpResponseCode > 0) {
      Serial.println(https.getString());
    }
  }

  https.end();
}

void setup() {

  Serial.begin(115200);

  pinMode(INPUT_SENSOR, INPUT_PULLUP);
  pinMode(OUTPUT_SENSOR, INPUT_PULLUP);

  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  attachInterrupt(
    digitalPinToInterrupt(INPUT_SENSOR),
    countInputPulse,
    FALLING
  );

  attachInterrupt(
    digitalPinToInterrupt(OUTPUT_SENSOR),
    countOutputPulse,
    FALLING
  );

  Wire.begin(21, 22);

  lcd.begin();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART WATER");

  lcd.setCursor(0, 1);
  lcd.print("LEAKAGE SYSTEM");

  delay(2000);
  lcd.clear();

  // Connect WiFi
  lcd.setCursor(0, 0);
  lcd.print("CONNECTING WIFI");

  connectWiFi();

  lcd.clear();

  if (WiFi.status() == WL_CONNECTED) {

    lcd.setCursor(0, 0);
    lcd.print("WIFI CONNECTED");

  } else {

    lcd.setCursor(0, 0);
    lcd.print("WIFI FAILED");
  }

  delay(2000);
  lcd.clear();

  previousTime = millis();
  previousUploadTime = millis();

  Serial.println("Water Leakage System Started");
}

void loop() {

  unsigned long currentTime = millis();

  // Reconnect WiFi when disconnected
  if (WiFi.status() != WL_CONNECTED &&
      currentTime - previousWiFiAttempt >= 10000) {

    previousWiFiAttempt = currentTime;

    Serial.println("Reconnecting WiFi...");
    WiFi.reconnect();
  }

  // Read sensors every second
  if (currentTime - previousTime >= READING_INTERVAL) {

    float elapsedTime =
      (currentTime - previousTime) / 1000.0;

    previousTime = currentTime;

    // Read sensor pulses safely
    noInterrupts();

    unsigned long inputCount = inputPulses;
    unsigned long outputCount = outputPulses;

    inputPulses = 0;
    outputPulses = 0;

    interrupts();

    // Calculate flow rates
    inputFlow =
      (inputCount / CALIBRATION_FACTOR) / elapsedTime;

    outputFlow =
      (outputCount / CALIBRATION_FACTOR) / elapsedTime;

    // Calculate difference
    flowDifference = inputFlow - outputFlow;

    // Instant leakage detection
    leakage = (flowDifference >= LEAKAGE_THRESHOLD);

    // Buzzer control
    digitalWrite(BUZZER, leakage ? HIGH : LOW);

    // Serial Monitor
    Serial.println("----------------------");

    Serial.print("Input Flow: ");
    Serial.print(inputFlow, 2);
    Serial.println(" L/min");

    Serial.print("Output Flow: ");
    Serial.print(outputFlow, 2);
    Serial.println(" L/min");

    Serial.print("Difference: ");
    Serial.print(flowDifference, 2);
    Serial.println(" L/min");

    if (leakage) {
      Serial.println("WARNING: WATER IS LEAKING!");
    } else {
      Serial.println("STATUS: NORMAL FLOW");
    }

    // LCD display
    if (leakage) {

      lcd.setCursor(0, 0);
      lcd.print("WATER IS LEAKING");

      lcd.setCursor(0, 1);
      lcd.print("                ");

    } else {

      lcd.setCursor(0, 0);
      lcd.print("IN:");
      lcd.print(inputFlow, 1);
      lcd.print(" OUT:");
      lcd.print(outputFlow, 1);
      lcd.print(" ");

      lcd.setCursor(0, 1);
      lcd.print("NORMAL FLOW     ");
    }
  }

  // Upload readings every 5 seconds
  if (currentTime - previousUploadTime >= UPLOAD_INTERVAL) {

    previousUploadTime = currentTime;

    uploadReadings();
  }
}
