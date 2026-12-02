#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include <FastLED.h>
#include <ArduinoJson.h>
#include <DHT.h>

const char* ssid = "iPhone de ryan";
const char* password = "ryangostoso";

WebServer server(80);

#define SERVO_PIN 18
#define BUZZER_PIN 19
#define LED_PIN 21
#define NUM_LEDS 8
#define DHT_PIN 22      
#define DHT_TYPE DHT22 

Servo servo;
CRGB leds[NUM_LEDS];
DHT dht(DHT_PIN, DHT_TYPE);

bool rainbowMode = false;
bool alarmeAtivo = false;  
float temperaturaAtual = 0.0;

const float LIMIAR_ALARME = 25.0; 

void responderErro(const char* msg) {
  server.send(400, "text/plain", msg);
}

void setServo() {
  if (!server.hasArg("plain")) { responderErro("JSON ausente"); return; }
  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) { responderErro("JSON invalido"); return; }

  int angle = constrain((int)doc["angle"] | 0, 0, 180);
  servo.write(angle);

  server.send(200, "text/plain", "Servo movido para " + String(angle) + " graus");
}

void setLed() {
  if (!server.hasArg("plain")) { responderErro("JSON ausente"); return; }
  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) { responderErro("JSON invalido"); return; }

  int r = constrain((int)doc["r"] | 0, 0, 255);
  int g = constrain((int)doc["g"] | 0, 0, 255);
  int b = constrain((int)doc["b"] | 0, 0, 255);

  rainbowMode = false;
  alarmeAtivo = false; 

  fill_solid(leds, NUM_LEDS, CRGB(r, g, b));
  FastLED.show();

  server.send(200, "text/plain", "RGB = (" + String(r) + "," + String(g) + "," + String(b) + ")");
}

void rainbow() {
  rainbowMode = true;
  alarmeAtivo = false;
  server.send(200, "text/plain", "Modo arco-iris ativado");
}

void ledOff() {
  rainbowMode = false;
  alarmeAtivo = false;
  FastLED.clear();
  FastLED.show();
  server.send(200, "text/plain", "LEDs apagados");
}

void beep() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(150);
    digitalWrite(BUZZER_PIN, LOW);  delay(150);
  }
  server.send(200, "text/plain", "Beep executado");
}

void statusESP() {
  JsonDocument doc;
  doc["ip"] = WiFi.localIP().toString();
  doc["wifi"] = WiFi.SSID();
  doc["rainbow"] = rainbowMode;
  doc["alarme"] = alarmeAtivo;
  doc["temperatura"] = temperaturaAtual; 

  String resposta;
  serializeJsonPretty(doc, resposta);
  server.send(200, "application/json", resposta);
}

void setup() {
  Serial.begin(115200);
  Serial.println("\nInicializando...");

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  servo.attach(SERVO_PIN);
  dht.begin(); 

  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.clear();
  FastLED.show();

  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado! IP: " + WiFi.localIP().toString());

  server.on("/", HTTP_GET, statusESP);
  server.on("/servo", HTTP_POST, setServo);
  server.on("/led", HTTP_POST, setLed);
  server.on("/rainbow", HTTP_POST, rainbow);
  server.on("/led/off", HTTP_POST, ledOff);
  server.on("/buzzer", HTTP_POST, beep);

  server.begin();
  Serial.println("Servidor iniciado!");
}

void loop() {
  server.handleClient();

  static unsigned long lastDHTRead = 0;
  unsigned long currentMillis = millis();

  if (currentMillis - lastDHTRead >= 2000) {
    lastDHTRead = currentMillis;
    float t = dht.readTemperature();
    
    if (!isnan(t)) {
      temperaturaAtual = t;
      Serial.printf("Temp Atual: %.2f °C\n", temperaturaAtual);
      
      if (temperaturaAtual >= LIMIAR_ALARME) {
        if (!alarmeAtivo) {
          alarmeAtivo = true;
          rainbowMode = false; 
        }
      } else {
        if (alarmeAtivo) {
          alarmeAtivo = false;
          FastLED.clear();
          FastLED.show();
          digitalWrite(BUZZER_PIN, LOW);
        }
      }
    } else {
      Serial.println("Erro ao ler o sensor DHT no loop principal.");
    }
  }
o
  if (alarmeAtivo) {
    static unsigned long lastAlarmeToggle = 0;
    static bool toggle = false;

    if (currentMillis - lastAlarmeToggle >= 200) {
      lastAlarmeToggle = currentMillis;
      toggle = !toggle;

      if (toggle) {
        fill_solid(leds, NUM_LEDS, CRGB::Red);
        digitalWrite(BUZZER_PIN, HIGH);
      } else {
        FastLED.clear();
        digitalWrite(BUZZER_PIN, LOW);
      }
      FastLED.show();
    }
  } 
  else if (rainbowMode) {
    static uint8_t hue = 0;
    static unsigned long lastRainbowUpdate = 0;
    
    if (currentMillis - lastRainbowUpdate >= 20) {
      lastRainbowUpdate = currentMillis;
      fill_rainbow(leds, NUM_LEDS, hue++, 20);
      FastLED.show();
    }
  }
}
