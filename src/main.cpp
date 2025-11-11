#include <Arduino.h>
#include <DHTesp.h>
#include <LiquidCrystal_I2C.h>

#define DHT_PIN     13
#define PIR_PIN     15
#define LED_PIR     32     // LED riêng cho PIR

DHTesp dht;
LiquidCrystal_I2C lcd(0x27, 16, 2); 

unsigned long lastReadTime = 0;
const unsigned long readInterval = 2000; // 2 giây

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIR, OUTPUT);  // LED dùng báo PIR

  dht.setup(DHT_PIN, DHTesp::DHT22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("ESP32 DHT22 PIR Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();

  Serial.println("ESP32 READY");
}

void loop() {
  unsigned long currentTime = millis();

  // --- Đọc DHT22 theo chu kỳ ---
  if (currentTime - lastReadTime >= readInterval) {
    lastReadTime = currentTime;

    TempAndHumidity data = dht.getTempAndHumidity();
    if (isnan(data.temperature) || isnan(data.humidity)) {
      Serial.println("[ERROR] DHT22 read failed!");
      return;
    }

    // Hiển thị LCD
    lcd.setCursor(0, 0);
    lcd.print("Temp:");
    lcd.print(data.temperature, 1);
    lcd.print("C   ");

    lcd.setCursor(0, 1);
    lcd.print("Humidity:");
    lcd.print(data.humidity, 1);
    lcd.print("%   ");

    Serial.printf("[DHT] Temp: %.1f*C | Humidity: %.1f%%\n",
                  data.temperature, data.humidity);
  }

  // --- Giám sát PIR ---
  int pirState = digitalRead(PIR_PIN);
  if (pirState == HIGH) {
    digitalWrite(LED_PIR, HIGH); // Bật LED ở GPIO32 khi có người
    Serial.println("[PIR] Motion detected! LED_PIR ON");
  } else {
    digitalWrite(LED_PIR, LOW);  // Tắt LED khi không có người
    Serial.println("[PIR] No motion. LED_PIR OFF");
  }

  delay(200);
}
