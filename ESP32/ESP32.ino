#include <WiFi.h>
#include <MQTT.h>
#include <DHT.h>

const char ssid[]       = "Acumastery Home"; //SSID WIFI
const char pass[]       = "cilibur2019"; //PASSWORD WIFI
const char* mqtt_server = "broker.emqx.io"; //MQTT Broker
const char* client_id   = "iwanciliburHardware"; //Harus Unix

#define RELAY1 13
#define RELAY2 14
//suhu//
#define suhu 33
#define tipedht DHT11
DHT dht(suhu, tipedht);
float temperatur, kelembapan;
//gas//
#define gas 32
WiFiClient net;
MQTTClient client;

unsigned long lastMillis = 0;

void connect() {
  Serial.print("checking wifi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }

  Serial.print("connecting...");
  while (!client.connect(client_id, "public", "public")) {
    Serial.print(".");
    delay(1000);
  }

  Serial.println("connected!");
  client.subscribe("IWAN160893/relay1");
  client.subscribe("IWAN160893/relay2");
  client.subscribe("IWAN160893/relay3");
}

void messageReceived(String &topic, String &payload) {
  Serial.println("Topik: {" + topic + "} | Isi Pesan: [" + payload + "]") ;
  if(topic == "IWAN160893/relay1" && payload=="ON"){
    Serial.println("RELAY MENYALA ABANGKUH");
    digitalWrite(RELAY1,HIGH);
  }
  if(topic == "IWAN160893/relay1" && payload=="OFF"){
    digitalWrite(RELAY1,LOW);
    Serial.println("RELAY PADAM ABANGKUH");
  }

  if(topic == "IWAN160893/relay2" && payload=="ON"){
    digitalWrite(RELAY2,HIGH);
    Serial.println("RELAY MENYALA ABANGKUH");
  }
  if(topic == "IWAN160893/relay2" && payload=="OFF"){
    digitalWrite(RELAY2,LOW);
    Serial.println("RELAY PADAM ABANGKUH");
  }
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  WiFi.begin(ssid, pass);
  pinMode(RELAY1,OUTPUT);
  pinMode(RELAY2,OUTPUT);
  client.begin(mqtt_server, net);
  client.onMessage(messageReceived);
  connect();
}

void loop() {
  client.loop();
  delay(10);  // <- fixes some issues with WiFi stability

  temperatur=dht.readTemperature();
  kelembapan=dht.readHumidity();
  int nilaigas=random(30,100); //analogRead(gas);
  
  Serial.print("Temperature : ");
  Serial.print(temperatur);
  Serial.print(" C ");
  Serial.print("Kelembapan : ");
  Serial.print(kelembapan);
  Serial.print(" Nilai Gas : ");
  Serial.print(nilaigas);
  Serial.println();

  if (!client.connected()) {
    connect();
  }

  // publish a message roughly every second.
  if (millis() - lastMillis > 1000) {
    lastMillis = millis();

    
    client.publish("IWAN160893/sensor1", String(temperatur));
    client.publish("IWAN160893/sensor2", String(kelembapan));
    client.publish("IWAN160893/sensor3", String(nilaigas));
  }
}
