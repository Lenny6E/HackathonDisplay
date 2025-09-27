#include <WiFi.h>           // For ESP32; use <ESP8266WiFi.h> for ESP8266
#include <PubSubClient.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();  

// WiFi credentials
const char* ssid = "Forum";
const char* password = "03Forum25";

// MQTT broker
const char* mqtt_server = "172.16.1.186";
const int mqtt_port = 1883;
const char* mqtt_topic = "face/emotion";

WiFiClient espClient;
PubSubClient client(espClient);

const int centerX1 = 80;  
const int centerX2 = 200;  
const int centerY = 120;
const int eyeWidth = 20;  
const int eyeHeight = 40;  
const int borderThickness = 3;
const int pupilRadius = 8;

String currentEmotion = "neutral"; // Default emotion

void drawEye(int x, int y, int pupilOffsetX, bool happy = false) {
  // Draw pill-shaped border
  for (int i = 0; i < borderThickness; i++) {
    tft.drawEllipse(x, y, eyeWidth + i, eyeHeight + i, TFT_WHITE);
  }

  // Draw pupil
  tft.fillCircle(x + pupilOffsetX, y, pupilRadius, TFT_WHITE);

  // Draw a small curve for "happy" emotion
  if (happy) {
    tft.drawArc(x, y + 10, 10, 8, 0, 180, TFT_BLUE, TFT_BLACK, true);

  }
}

void setup_wifi() {
  delay(10);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  currentEmotion = message;
  Serial.println("Received emotion: " + currentEmotion);
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32Face")) {
      client.subscribe(mqtt_topic);
    } else {
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(2);
  tft.fillScreen(TFT_BLACK);

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  // Draw initial eyes
  drawEye(centerX1, centerY, 0);
  drawEye(centerX2, centerY, 0);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Erase previous eyes
  tft.fillEllipse(centerX1, centerY, eyeWidth + borderThickness, eyeHeight + borderThickness, TFT_BLACK);
  tft.fillEllipse(centerX2, centerY, eyeWidth + borderThickness, eyeHeight + borderThickness, TFT_BLACK);

  int pupilOffset = 0;
  bool happy = false;

  // Decide pupil offset and emotion based on MQTT message
  if (currentEmotion == "happy") {
    happy = true;
    pupilOffset = random(-5, 6);
  } else if (currentEmotion == "sad") {
    pupilOffset = random(-3, 4);
  } else if (currentEmotion == "angry") {
    pupilOffset = random(-10, 11);
  } else { // neutral
    pupilOffset = 0;
  }

  drawEye(centerX1, centerY, pupilOffset, happy);
  drawEye(centerX2, centerY, pupilOffset, happy);

  delay(500);
}



/* Das muss es sein
Guessed Channel Layout for Input Stream #0.0 : mono
Input #0, wav, from '/usr/share/sounds/alsa/Front_Center.wav':
  Duration: 00:00:01.43, bitrate: 768 kb/s
  Stream #0:0: Audio: pcm_s16le ([1][0][0][0] / 0x0001), 48000 Hz, mono, s16, 768 kb/s


so sieht es aus:
[mp3 @ 0x55ba609410] Estimating duration from bitrate, this may be inaccurate
Input #0, mp3, from 'Answers/output.wav':
  Duration: 00:00:02.33, start: 0.000000, bitrate: 160 kb/s
  Stream #0:0: Audio: mp3, 24000 Hz, mono, fltp, 160 kb/s
At least one output file must be specified
*/