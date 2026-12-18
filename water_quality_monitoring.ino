# Water-Quality-Monitoring.ino
Mini Project - Water Quality Monitoring System


// LCD configuration
hd44780_I2Cexp lcd(0x27);

// Blynk timer#define BLYNK_TEMPLATE_ID "TMPL3MZPHL8bM"
#define BLYNK_TEMPLATE_NAME "Water Quality Monitoring"
#define BLYNK_AUTH_TOKEN "-uEwXCc-x0jYG83WxGqeKfXCiAAIAvyW"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

// WiFi credentials
char ssid[] = "One Plus 6";
char pass[] = "0987654321";

// Hardware pins
#define TDS_PIN 34
#define SDA_PIN 21
#define SCL_PIN 22

BlynkTimer timer;

// Global variables
float tdsValue = 0.0;
float ecCalibration = 1.0;

bool lcdAvailable = false;

// Read TDS sensor voltage
float readTDSVoltage() {
  uint32_t total = 0;

  for (int i = 0; i < 30; i++) {
    total += analogReadMilliVolts(TDS_PIN);
  }

  return total / 30.0 / 1000.0;
}

// Update LCD display
void updateLCD() {

  if (!lcdAvailable) {
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print(" Water Quality  ");

  // Clear second row
  lcd.setCursor(0, 1);
  lcd.print("                ");

  lcd.setCursor(0, 1);
  lcd.print("TDS: ");
  lcd.print(tdsValue, 0);
  lcd.print(" ppm");
}

// Read TDS sensor
void readSensors() {

  float voltage = readTDSVoltage();

  float adjustedVoltage =
    voltage * ecCalibration;

  // TDS calculation assuming 25 C
  tdsValue = (
    133.42 * pow(adjustedVoltage, 3)
    - 255.86 * pow(adjustedVoltage, 2)
    + 857.39 * adjustedVoltage
  ) * 0.5;

  if (tdsValue < 0) {
    tdsValue = 0;
  }

  // Serial Monitor output
  Serial.println();
  Serial.println("==========================");
  Serial.println(" WATER QUALITY MONITORING ");
  Serial.println("==========================");

  Serial.print("WiFi: ");
  Serial.println(
    WiFi.status() == WL_CONNECTED
    ? "Connected"
    : "Disconnected"
  );

  Serial.print("Blynk: ");
  Serial.println(
    Blynk.connected()
    ? "Online"
    : "Offline"
  );

  Serial.print("LCD initialization: ");
  Serial.println(
    lcdAvailable
    ? "Successful"
    : "Failed"
  );

  Serial.print("Sensor Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  Serial.print("TDS: ");
  Serial.print(tdsValue, 0);
  Serial.println(" ppm");

  // Update LCD
  updateLCD();

  // Send TDS data to Blynk
  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, tdsValue);
    Serial.println("Data sent to Blynk");
  } else {
    Serial.println("Offline monitoring active");
  }
}

// WiFi and Blynk reconnection
void checkConnection() {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi disconnected");
    Serial.println("Reconnecting to WiFi...");

    WiFi.reconnect();
    return;
  }

  if (!Blynk.connected()) {

    Serial.println("WiFi connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    Serial.println("Connecting to Blynk...");

    if (Blynk.connect(1000)) {
      Serial.println("BLYNK CONNECTED SUCCESSFULLY!");
    } else {
      Serial.println("BLYNK CONNECTION FAILED!");
    }
  }
}

// Setup
void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("Starting Water Quality Monitoring");

  // ADC configuration
  pinMode(TDS_PIN, INPUT);
  analogReadResolution(12);

  // I2C configuration
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  delay(1000);

  // Initialize LCD
  int lcdStatus = lcd.begin(16, 2);

  if (lcdStatus == 0) {

    lcdAvailable = true;

    lcd.backlight();
    lcd.clear();

    lcd.setCursor(1, 0);
    lcd.print("Water Quality");

    lcd.setCursor(3, 1);
    lcd.print("Monitoring");

    Serial.println("LCD initialization successful");

  } else {

    lcdAvailable = false;

    Serial.print("LCD initialization failed: ");
    Serial.println(lcdStatus);

    Serial.println("Continuing without LCD");
  }

  // Ick connections every 10 seconds
  timer.setInterval(10000L, checkConnection);

  Serial.println("System initialized!");
}

// Main loop
void loop() {

  if (Blynk.connected()) {
    Blynk.run();
  }

  timer.run();
}nitialize WiFi
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, pass);

  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  // Initialize Blynk
  Blynk.config(
    BLYNK_AUTH_TOKEN,
    "blynk.cloud",
    80
  );

  // Read TDS every 2 seconds
  timer.setInterval(2000L, readSensors);

  // Che
