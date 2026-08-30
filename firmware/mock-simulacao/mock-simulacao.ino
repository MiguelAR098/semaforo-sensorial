/*
  ============================================================================
  Semáforo Sensorial — Versão MOCK / SIMULAÇÃO
  ============================================================================
  Esta foi a PRIMEIRA versão do firmware, escrita antes da chegada dos
  componentes físicos (LED WS2812 e microfone INMP441). Em vez de ler um
  sensor de verdade, ela gera valores de dB simulados (função generateMockDB)
  para validar, desde cedo, toda a cadeia de comunicação ESP32 -> Backend.

  Ela não foi usada no protótipo final apresentado — serviu apenas como prova
  de conceito da integração HTTP/JSON. O firmware realmente instalado no
  protótipo está em firmware/prototipo-final.

  Para "religar" um microfone real no lugar do mock, troque USE_MOCK para 0
  e implemente a leitura via I2S do INMP441 (pinagem ainda não finalizada
  nesta versão).
  ============================================================================
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Adafruit_NeoPixel.h>
#include <math.h>
#include <time.h>

// ==== Config Wi-Fi ====
// NUNCA suba credenciais reais para o GitHub — substitua os valores abaixo
// pelos dados da sua rede antes de compilar (ou use um arquivo de config
// separado ignorado pelo .gitignore).
const char* ssid = "SEU_WIFI_SSID";
const char* password = "SUA_SENHA_WIFI";
const char* serverUrl = "http://IP_DO_SEU_BACKEND:5000/api/dados";

// ==== Device ====
const char* DEVICE_ID = "esp32-01";
const char* ROOM_NAME = "Sala 01";   // <<< identifique a sala
const int SEND_INTERVAL_MS = 5000;

// ==== NeoPixel ====
#define LED_PIN 5
#define NUM_LEDS 1
Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// ==== Flag para mock ====
// 1 = mock ativo, 0 = microfone real
#define USE_MOCK 1

// ==== Mock: gera dB simulados (25~70 dB) ====
float generateMockDB() {
  static unsigned long t = 0;
  t++;
  float base = 40.0 + (sin(t * 0.1) * 15.0); // varia ~25-55 dB
  float noise = random(-200, 200) / 100.0;   // +-2 dB
  return base + noise;
}

#if USE_MOCK
#define readMicDB() generateMockDB()
void i2s_install() {} // função dummy para evitar erro
#else
#include "driver/i2s.h"
// Configuração do microfone INMP441 seria colocada aqui
#endif

// ==== Função de animação suave para o NeoPixel ====
void fadeToColor(uint8_t r, uint8_t g, uint8_t b, int steps = 50, int delayMs = 15) {
  uint32_t currentColor = strip.getPixelColor(0);
  uint8_t cr = (currentColor >> 16) & 0xFF;
  uint8_t cg = (currentColor >> 8) & 0xFF;
  uint8_t cb = currentColor & 0xFF;

  for (int i = 1; i <= steps; i++) {
    uint8_t nr = cr + ((r - cr) * i) / steps;
    uint8_t ng = cg + ((g - cg) * i) / steps;
    uint8_t nb = cb + ((b - cb) * i) / steps;
    strip.setPixelColor(0, strip.Color(nr, ng, nb));
    strip.show();
    delay(delayMs);
  }
}

// ==== Define cor do LED conforme intensidade ====
void setColor(float dB) {
  if (dB <= 50) {
    fadeToColor(0, 255, 0); // Verde
    Serial.println("LED: Verde (calmo)");
  } else if (dB <= 65) {
    fadeToColor(0, 0, 255); // Azul
    Serial.println("LED: Azul (moderado)");
  } else {
    fadeToColor(255, 105, 180); // Rosa
    Serial.println("LED: Rosa (muito barulho)");
  }
}

// ==== Envio JSON para servidor ====
bool postJSON(const char* url, const String &json, String &serverResponse) {
  HTTPClient http;
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  int httpCode = http.POST(json);
  if (httpCode > 0) {
    serverResponse = http.getString();
    http.end();
    return (httpCode == 200 || httpCode == 201);
  } else {
    serverResponse = String("HTTP POST error: ") + String(httpCode);
    http.end();
    return false;
  }
}

// ==== Conexão Wi-Fi ====
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 40) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi conectado: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nFalha WiFi");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  connectWiFi();
  strip.begin();
  strip.show();
  i2s_install(); // chamada segura
  Serial.println("Sistema iniciado");

  // Sincronizar hora com NTP
  configTime(-3 * 3600, 0, "pool.ntp.org"); // fuso horário -3h (Brasília)
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();

  float levelDB = readMicDB();
  Serial.printf("Medição: %.2f dB\n", levelDB);

  setColor(levelDB);

  // Pega hora atual
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  char timeStr[6];
  strftime(timeStr, sizeof(timeStr), "%H:%M", &timeinfo);

  StaticJsonDocument<256> doc;
  doc["device_id"] = DEVICE_ID;
  doc["room"] = ROOM_NAME;
  doc["timestamp"] = millis();
  doc["time"] = timeStr;  // hh:mm
  doc["level_db"] = String(levelDB, 2);

  String payload;
  serializeJson(doc, payload);
  Serial.println("Enviando: " + payload);

  String serverResp;
  bool ok = postJSON(serverUrl, payload, serverResp);
  if (!ok) {
    Serial.println("Erro ao enviar: " + serverResp);
  } else {
    Serial.println("Resposta do servidor: " + serverResp);
  }

  delay(SEND_INTERVAL_MS);
}
