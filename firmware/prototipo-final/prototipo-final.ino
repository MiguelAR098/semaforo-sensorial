/*
  ============================================================================
  Semáforo Sensorial — Firmware do PROTÓTIPO FINAL
  ============================================================================
  Versão efetivamente montada, calibrada e apresentada ao professor
  orientador (out-nov/2025). Usa:

    - ESP32 (placa de expansão + protoboard)
    - Sensor de som analógico HW-485 (pino SOUND_PIN)
    - Anel de LEDs endereçáveis WS2812B (24 LEDs, biblioteca FastLED)

  Diferente da versão mock, aqui o "nível de ruído" não é medido em
  decibéis calibrados: o sensor HW-485 é lido de forma analógica e o
  código calcula a AMPLITUDE DE PICO A PICO do sinal em uma janela de
  tempo (medirAmplitudeDePico). Essa amplitude é comparada a dois
  limiares (LIMIAR_MEDIO / LIMIAR_ALTO) para decidir a cor do LED e é o
  valor enviado ao backend no campo "decibeis" do JSON — na prática, é
  uma grandeza relativa de volume, não um valor de dB calibrado (ver
  limitações no README principal do repositório).
  ============================================================================
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <FastLED.h>

// -----------------------------------------------------------------------
// --- 1. CONFIGURAÇÕES DA REDE (AJUSTE) ----------------------------------
// -----------------------------------------------------------------------
// NUNCA suba credenciais reais para o GitHub — substitua os valores abaixo
// pelos dados da sua rede antes de compilar (ou use um arquivo de config
// separado ignorado pelo .gitignore).
const char* ssid = "SEU_WIFI_SSID";           // Nome da sua rede Wi-Fi
const char* password = "SUA_SENHA_WIFI";      // Senha da sua rede Wi-Fi

// -----------------------------------------------------------------------
// --- 2. CONFIGURAÇÕES DO PROJETO E ENDEREÇO DO BACK-END (AJUSTE) -------
// -----------------------------------------------------------------------
const int ID_DESTA_SALA = 1;
// Endpoint do backend real: POST /leituras/esp (responde 201 Created)
const char* serverName = "http://IP_DO_SEU_BACKEND:3000/leituras/esp";
// Chave enviada no header x-api-key. Nunca suba a chave real ao GitHub.
const char* API_KEY = "SUA_CHAVE_API";

// -----------------------------------------------------------------------
// --- 3. CONFIGURAÇÕES DO LED WS2812 ------------------------------------
// -----------------------------------------------------------------------
#define NUM_LEDS 24
#define LED_PIN 23
#define COLOR_ORDER GRB
#define CHIPSET WS2812B

CRGB leds[NUM_LEDS];
CRGB corAnterior = CRGB::Black;

// -----------------------------------------------------------------------
// --- 4. CONFIGURAÇÕES DO SENSOR DE SOM ---------------------------------
// -----------------------------------------------------------------------
#define SOUND_PIN 34
const int ADC_MAX_VALUE = 4095; // Valor máximo de leitura (ESP32 ADC de 12 bits)

// -----------------------------------------------------------------------
// --- 5. LIMIARES DE RUÍDO E CORES (TRÊS ZONAS DE AMPLITUDE) ------------
// -----------------------------------------------------------------------
// Estes são os pontos de corte para a amplitude de pico-a-pico medida.
// *** CALIBRE ESTES VALORES CONFORME O AMBIENTE/SALA ***
const int LIMIAR_MEDIO = 100;   // Se amplitude >= 100, muda para Amarelo
const int LIMIAR_ALTO = 400;    // Se amplitude >= 400, muda para Vermelho

const CRGB COR_BAIXO = CRGB::Green;
const CRGB COR_MEDIO = CRGB::Yellow;
const CRGB COR_ALTO  = CRGB::Red;

// -----------------------------------------------------------------------
// --- Variáveis de Controle de Tempo ------------------------------------
// -----------------------------------------------------------------------
unsigned long tempoAnteriorEnvio = 0;
const long intervaloEnvio = 5000; // Envia dados a cada 5 segundos (5000 ms)
int loadingSpinnerPos = 0;

// #######################################################################
// #                            FUNÇÕES DE ANIMAÇÃO                       #
// #######################################################################

void animacaoCarregamento() {
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  leds[loadingSpinnerPos] = CRGB::Blue;
  if (loadingSpinnerPos > 0) {
    leds[loadingSpinnerPos - 1] = CRGB(0, 0, 50);
  } else {
    leds[NUM_LEDS - 1] = CRGB(0, 0, 50);
  }

  FastLED.show();
  delay(50);
  loadingSpinnerPos++;
  if (loadingSpinnerPos >= NUM_LEDS) {
    loadingSpinnerPos = 0;
  }
}

void transicaoCor(CRGB novaCor) {
  if (novaCor == corAnterior) {
    return;
  }

  Serial.print("Iniciando Transição de Cor para: ");
  if (novaCor == COR_BAIXO) Serial.println("VERDE");
  else if (novaCor == COR_MEDIO) Serial.println("AMARELO");
  else if (novaCor == COR_ALTO) Serial.println("VERMELHO");

  // Anima a troca de cor LED por LED
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = novaCor;
    FastLED.show();
    delay(10);
  }

  corAnterior = novaCor;
}

// Função para tentar a conexão Wi-Fi
void conectarWiFi() {
  Serial.println("Conectando ao Wi-Fi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    animacaoCarregamento();
  }

  // Animação de sucesso (pisca verde)
  fill_solid(leds, NUM_LEDS, CRGB::Green);
  FastLED.show();
  delay(1000);
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();

  Serial.println("\nCONECTADO!");
  Serial.print("Endereço IP da ESP32: ");
  Serial.println(WiFi.localIP());
}

// Função dedicada para envio HTTP
void enviarDadosHTTP(int valorSensor) {
  Serial.print("--- Enviando dados via HTTP. Amplitude: ");
  Serial.print(valorSensor);
  Serial.println(" ---");

  HTTPClient http;

  // Payload: { "id_sala": 1, "decibeis": 123.00 }  (decimal com ponto, 2 casas)
  String jsonPayload = "{\"id_sala\":" + String(ID_DESTA_SALA) + ", \"decibeis\":" + String((float)valorSensor, 2) + "}";

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("ERRO: Wi-Fi desconectado. Não foi possível enviar.");
    return;
  }

  http.begin(serverName);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("x-api-key", API_KEY);

  int httpResponseCode = http.POST(jsonPayload);

  Serial.print("Payload JSON enviado: ");
  Serial.println(jsonPayload);

  // Sucesso esperado: 201 (Created); qualquer 2xx é aceito
  if (httpResponseCode >= 200 && httpResponseCode <= 299) {
    Serial.print("HTTP OK. Codigo: ");
    Serial.println(httpResponseCode);
  } else {
    Serial.print("ERRO HTTP. Codigo: ");
    Serial.println(httpResponseCode);
    Serial.print("Detalhe do Erro: ");
    Serial.println(http.errorToString(httpResponseCode).c_str());
  }

  http.end();
}

// #######################################################################
// #                       FUNÇÃO DE LEITURA CORRIGIDA                   #
// #######################################################################
/**
 * Amostra o sinal analógico por um período e calcula a amplitude de pico-a-pico.
 */
int medirAmplitudeDePico(int tempoAmostragemMs) {
  unsigned long tempoInicio = millis();
  int valorMinimo = ADC_MAX_VALUE;
  int valorMaximo = 0;

  while (millis() - tempoInicio < tempoAmostragemMs) {
    int leitura = analogRead(SOUND_PIN);
    if (leitura < valorMinimo) {
      valorMinimo = leitura;
    }
    if (leitura > valorMaximo) {
      valorMaximo = leitura;
    }
  }

  // A amplitude é a diferença entre o pico e o vale.
  return valorMaximo - valorMinimo;
}

// #######################################################################
// #                                SETUP                                #
// #######################################################################

void setup() {
  Serial.begin(115200);

  FastLED.addLeds<CHIPSET, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(100);

  conectarWiFi();
}

// #######################################################################
// #                                LOOP                                 #
// #######################################################################

void loop() {
  // Garante que o Wi-Fi esteja conectado
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi desconectado. Tentando reconexão...");
    conectarWiFi();
  }

  // --- A. LEITURA E CONTROLE DO LED ---

  // Mede a amplitude de pico durante 50ms
  int leitura_amplitude = medirAmplitudeDePico(50);
  CRGB proximaCor;

  Serial.print("Amplitude de Pico (Volume): ");
  Serial.println(leitura_amplitude);

  // Define a próxima cor baseada na amplitude (lógica de três zonas)
  if (leitura_amplitude < LIMIAR_MEDIO) {
    // Ruído Baixo: < LIMIAR_MEDIO (ex: < 100)
    proximaCor = COR_BAIXO; // Verde
  } else if (leitura_amplitude < LIMIAR_ALTO) {
    // Ruído Médio: >= LIMIAR_MEDIO E < LIMIAR_ALTO (ex: 100 <= x < 400)
    proximaCor = COR_MEDIO; // Amarelo
  } else {
    // Ruído Alto: >= LIMIAR_ALTO (ex: >= 400)
    proximaCor = COR_ALTO; // Vermelho
  }

  // Executa a transição de cor LED por LED, apenas se a cor mudou
  if (proximaCor != corAnterior) {
    transicaoCor(proximaCor);
  }

  // --- B. COMUNICAÇÃO HTTP (NÃO-BLOQUEANTE) ---

  unsigned long tempoAtual = millis();

  if (tempoAtual - tempoAnteriorEnvio >= intervaloEnvio) {
    tempoAnteriorEnvio = tempoAtual;

    // Envia a amplitude (representa o volume)
    enviarDadosHTTP(leitura_amplitude);
  }
}
