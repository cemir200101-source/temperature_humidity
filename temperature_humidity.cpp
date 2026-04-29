#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include <Adafruit_AHTX0.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "config.h"


// DS18B20'nin bağlı olduğu pin
const int ONE_WIRE_BUS = 2; // GPIO2'ye bağlı

Adafruit_AHTX0 aht;
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// MQTT Bağlantı Ayarlarıß
WiFiClient client;
Adafruit_MQTT_Client mqtt(&client,AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

// Feed Tanımları 
Adafruit_MQTT_Publish p_sicaklik = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/hava-sicakligi");
Adafruit_MQTT_Publish p_nem = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/hava-nemi");
Adafruit_MQTT_Publish p_toprak = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/toprak-sicakligi");

void setup() {
  Serial.begin(115200);
  Serial.println("Sistem başlatılıyor...");

  // AHT10 başlatma
  if (!aht.begin()) {
    Serial.println("AHT10 sensörü bulunamadı!");
  } else {
    Serial.println("AHT10 hazır.");
  }

  // DS18B20 başlatma
  sensors.begin();
}

void loop() {
  // MQTT Bağlantısını Kontrol Et
  MQTT_connect();
  // AHT10 verileri 
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp);

  // DS18B20 verileri
  sensors.requestTemperatures();
  float dsTemp = sensors.getTempCByIndex(0);

  // Verileri Adafruit IO'ya Gönder
  Serial.print("Veriler gonderiliyor... ");
  p_sicaklik.publish(temp.temperature);
  p_nem.publish(humidity.relative_humidity);
  p_toprak.publish(dsTemp);
  Serial.println("Tamam!");

  delay(10000); // 10 saniyede bir veri gönder 
}

void MQTT_connect() {
  int8_t ret;
  if (mqtt.connected()) return;
  Serial.print("MQTT'ye baglaniliyor... ");
  while ((ret = mqtt.connect()) != 0) {
    Serial.println(mqtt.connectErrorString(ret));
    Serial.println("5 saniye sonra tekrar denenecek...");
    mqtt.disconnect();
    delay(5000);
  }
  Serial.println("MQTT Baglandi!");
}