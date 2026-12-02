
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqttServer = "test.mosquitto.org";
const int mqttPort = 1883;

const char* mqttTopic = "deepika/eee/level3/ldr";

const int ldrPin = 34;

WiFiClient espClient;
PubSubClient mqtt(espClient);

unsigned long previousSensorTime = 0;
unsigned long previousWiFiTime = 0;
unsigned long previousMQTTTime = 0;

const unsigned long sensorInterval = 2000;
const unsigned long reconnectInterval = 5000;

struct Reading {
  int value;
  unsigned long id;
};

Reading buffer[10];

int head = 0;
int tail = 0;
int count = 0;

unsigned long readingID = 0;

void addReading(int value) {

  if (count == 10) {
    head = (head + 1) % 10;
    count--;
    Serial.println("Oldest reading dropped");
  }

  buffer[tail].value = value;
  buffer[tail].id = ++readingID;

  tail = (tail + 1) % 10;
  count++;

  Serial.println("Reading stored in buffer");
}

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  if (millis() - previousWiFiTime >= reconnectInterval) {

    previousWiFiTime = millis();

    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid, password);
  }
}

void connectMQTT() {

  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) {
    return;
  }

  if (millis() - previousMQTTTime >= reconnectInterval) {

    previousMQTTTime = millis();

    Serial.println("Connecting to MQTT...");

    if (mqtt.connect("DeepikaESP32Level3")) {
      Serial.println("MQTT Connected!");
    } else {
      Serial.println("MQTT connection failed");
    }
  }
}

void publishReading() {

  if (!mqtt.connected() || count == 0) {
    return;
  }

  Reading current = buffer[head];

  char payload[80];

  snprintf(payload, sizeof(payload),
           "{\"id\":%lu,\"ldr\":%d}",
           current.id, current.value);

  if (mqtt.publish(mqttTopic, payload)) {

    Serial.print("Published: ");
    Serial.println(payload);

    head = (head + 1) % 10;
    count--;
  }
}

void setup() {

  Serial.begin(115200);

  WiFi.mode(WIFI_STA);

  mqtt.setServer(mqttServer, mqttPort);

  Serial.println("Level 3 IoT Project Started");

  WiFi.begin(ssid, password);
}

void loop() {

  unsigned long currentTime = millis();

  // Read LDR every 2 seconds
  if (currentTime - previousSensorTime >= sensorInterval) {

    previousSensorTime = currentTime;

    int sensorValue = analogRead(ldrPin);

    Serial.print("LDR Value: ");
    Serial.println(sensorValue);

    addReading(sensorValue);
  }

  // Maintain WiFi connection
  connectWiFi();

  // Maintain MQTT connection
  connectMQTT();

  // Process MQTT
  if (mqtt.connected()) {
    mqtt.loop();
  }

  // Publish buffered readings
  publishReading();
}
