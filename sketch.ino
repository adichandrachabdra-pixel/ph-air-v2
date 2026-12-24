#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---- WiFi simulator Wokwi (jangan diubah untuk simulasi) ----
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

// ---- Adafruit IO: ganti dengan akunmu ----
#define AIO_SERVER   "io.adafruit.com"
#define AIO_PORT     1883
#define AIO_USERNAME "GANTI_USERNAME_ANDA"
#define AIO_KEY      "GANTI_AIO_KEY_ANDA"
#define AIO_FEED     AIO_USERNAME "/feeds/ph-air"

// ---- Pin ----
#define PH_PIN      34   // potensiometer (simulasi sensor pH)
#define LED_ASAM    25   // merah  : pH < 6.5
#define LED_NETRAL  26   // hijau  : 6.5 - 8.5
#define LED_BASA    27   // biru   : pH > 8.5
#define OLED_SDA    21
#define OLED_SCL    22

// ---- Kalibrasi linear: ADC mentah yang mewakili pH 0 dan pH 14 ----
const float ADC_PH0  = 0.0;
const float ADC_PH14 = 4095.0;

const unsigned long PUBLISH_INTERVAL_MS = 10000;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
WiFiClient net;
PubSubClient mqtt(net);
unsigned long lastPublish = 0;

void printCentered(const char* text, int y, int size) {
  int w = strlen(text) * 6 * size;
  display.setTextSize(size);
  display.setCursor((128 - w) / 2, y);
  display.print(text);
}

void showBootMessage(const char* line1, const char* line2) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  printCentered(line1, 18, 1);
  printCentered(line2, 32, 1);
  display.display();
}

void connectWiFi() {
  showBootMessage("Menghubungkan", "ke WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi OK, IP: ");
  Serial.println(WiFi.localIP());
}

void connectMqtt() {
  while (!mqtt.connected()) {
    String clientId = "wokwi-ph-" + String(random(0xFFFF), HEX);
    Serial.print("Menghubungkan MQTT...");
    if (mqtt.connect(clientId.c_str(), AIO_USERNAME, AIO_KEY)) {
      Serial.println(" OK");
    } else {
      Serial.printf(" gagal (rc=%d), coba lagi\n", mqtt.state());
      delay(3000);
    }
  }
}

float readPH() {
  long sum = 0;
  for (int i = 0; i < 16; i++) {
    sum += analogRead(PH_PIN);
    delay(5);
  }
  float adc = sum / 16.0;
  float ph = (adc - ADC_PH0) * 14.0 / (ADC_PH14 - ADC_PH0);
  return constrain(ph, 0.0, 14.0);
}

void updateLeds(float ph) {
  digitalWrite(LED_ASAM,   ph < 6.5);
  digitalWrite(LED_NETRAL, ph >= 6.5 && ph <= 8.5);
  digitalWrite(LED_BASA,   ph > 8.5);
}

void updateDisplay(float ph) {
  const char* status = ph < 6.5 ? "ASAM" : (ph > 8.5 ? "BASA" : "NETRAL");
  char valueText[8];
  snprintf(valueText, sizeof(valueText), "%5.2f", ph);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("pH Meter Air");
  display.setCursor(86, 0);
  display.print(mqtt.connected() ? "MQTT:OK" : "MQTT:--");

  printCentered(valueText, 14, 3);
  printCentered(status, 42, 1);

  // Bar skala pH 0 - 14
  display.drawRect(4, 54, 120, 8, SSD1306_WHITE);
  int fill = (int)(ph / 14.0 * 118.0);
  if (fill > 0) display.fillRect(5, 55, fill, 6, SSD1306_WHITE);
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_ASAM, OUTPUT);
  pinMode(LED_NETRAL, OUTPUT);
  pinMode(LED_BASA, OUTPUT);
  analogReadResolution(12);

  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

  connectWiFi();

  mqtt.setServer(AIO_SERVER, AIO_PORT);
  mqtt.setKeepAlive(30);
}

void loop() {
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();

  float ph = readPH();
  updateLeds(ph);
  updateDisplay(ph);

  if (millis() - lastPublish >= PUBLISH_INTERVAL_MS) {
    lastPublish = millis();
    char payload[8];
    dtostrf(ph, 4, 2, payload);
    bool ok = mqtt.publish(AIO_FEED, payload);
    Serial.printf("Kirim pH %.2f ke Adafruit IO: %s\n", ph, ok ? "sukses" : "gagal");
  }

  delay(200);
}
