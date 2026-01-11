#include <MQTTClient.h>
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>

const char* ssid = "iot_68";
const char* password = "88451336";

WiFiClientSecure client;

const char* BROKER =  
"280d704b5d74464fae6bfbf496832b0c.s1.eu.hivemq.cloud";
int BROKER_PORT = 8883;
const char* MQTT_MY_CLIENT_ID = "esp_05";
const char* MQTT_USERNAME = "esp_05";
const char* MQTT_PASSWORD = "ioT_12345678";
const char* SUBSCRIBE_TOPIC = "/iot_05/receive";
const char* PUBLISH_TOPIC = "/iot_05/send";
const int interval_time = 5000;
unsigned long lastPublishTime = 0;
MQTTClient mqtt = MQTTClient(128);

/*void mqtt.begin(String broker, int broker_port, <WiFiClientSecure class>client);
void mqtt.onMessage(<fn callback>(String &topic, String &payload));
bool mqtt.connect(String mqtt_my_client_id);
bool mqtt.connected();
bool mqtt.subscribe(String subscribe_topic);
bool mqtt.publish(String publish_topic, String payload);
bool mqtt.loop();
void publish_fn();*/


void setup() {
  Serial.begin(9600);
  Serial.println("\nStart connect WiFi ...");

  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting... ");
    Serial.printf("Connection Status %d\n", WiFi.status());
    delay(1000);
  }

  Serial.print("Wi-Fi connected.");
  Serial.print("\nIP Address: ");
  Serial.println(WiFi.localIP());

  //avoid TLS checking
  client.setInsecure(); 

  connectToMQTT();
}

void messageHandler(String &topic, String &payload){
  Serial.println(topic + " " + payload);
}

void connectToMQTT(){
  mqtt.begin(BROKER, BROKER_PORT, client);
  mqtt.onMessage(messageHandler);
  Serial.print("ESP8266 - Connecting to MQTT broker");

  while(!mqtt.connect(MQTT_MY_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD)) {
    Serial.print(".");
    delay(100);
  }
  Serial.println();

  if(!mqtt.connected()){
    Serial.println("Timeout!");
    return;
  }

  Serial.println("MQTT Connected");

  if(mqtt.subscribe( SUBSCRIBE_TOPIC )){
    Serial.print("Subscribe to the to pic: ");
    Serial.println(SUBSCRIBE_TOPIC);
  }
  else{
    Serial.print("Failed to subscribe to the topic: ");
    Serial.println(SUBSCRIBE_TOPIC);
  }

}

void publish_fn(){
  String payload = "{\"value\":\"1234\"}";
  mqtt.publish(PUBLISH_TOPIC, payload);
}

void loop() {
  mqtt.loop();

  if(millis() - lastPublishTime > interval_time){
    publish_fn();
    lastPublishTime = millis();
  }
}
