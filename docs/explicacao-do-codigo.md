# Explicação do código, passo a passo

Guia para entender o firmware do protótipo final
([`prototipo-final.ino`](../firmware/prototipo-final/prototipo-final.ino)),
escrito de forma simples, no formato usado para apresentar o projeto em
seminário.

## Visão geral

O dispositivo mede o volume do ambiente com um sensor de som, mostra o nível
em um anel de LEDs (verde, amarelo ou vermelho) e envia a medição a um
servidor pela rede Wi-Fi.

```
Sensor de som → ESP32 → mede o volume → cor dos LEDs
                          └→ a cada 5 s envia o valor ao backend (HTTP POST)
```

## Ligações do circuito

| Componente | Pino do componente | Pino do ESP32 |
|------------|--------------------|---------------|
| Sensor HW-485 | `AO` (saída analógica) | GPIO 34 (entrada ADC) |
| Sensor HW-485 | `VCC` / `GND` | 3V3 / GND |
| Anel WS2812B | `DIN` | GPIO 23 |
| Anel WS2812B | `VCC` / `GND` | 5 V / GND (GND em comum com o ESP32) |

Os pinos são definidos no topo do código (`SOUND_PIN`, `LED_PIN`). Com 24
LEDs, uma fonte externa de 5 V é mais segura que a USB do ESP32; veja
[problemas-e-solucoes.md](problemas-e-solucoes.md).

## Bibliotecas

- `WiFi.h`: conexão do ESP32 à rede.
- `HTTPClient.h`: requisições HTTP ao servidor.
- `FastLED.h`: controle dos LEDs endereçáveis.

## 1. Configurações (topo do arquivo)

| Variável | Para que serve |
|----------|----------------|
| `ssid` / `password` | Rede Wi-Fi |
| `ID_DESTA_SALA` | Identifica a sala no servidor |
| `serverName` | URL do backend |
| `NUM_LEDS` / `LED_PIN` | Quantidade de LEDs e pino de dados |
| `SOUND_PIN` | Pino ADC ligado ao sensor |
| `LIMIAR_MEDIO` / `LIMIAR_ALTO` | Cortes de amplitude entre verde, amarelo e vermelho |

## 2. `setup()`

Inicia a serial, configura o anel (`FastLED.addLeds`, brilho 100) e chama
`conectarWiFi()`.

## 3. Conexão Wi-Fi: `conectarWiFi()`

Tenta conectar enquanto `animacaoCarregamento()` mostra uma bolinha azul
girando no anel. Ao conectar, os LEDs piscam em verde por 1 segundo e o IP do
ESP32 é impresso na serial.

## 4. Medição: `medirAmplitudeDePico(ms)`

Lê o sensor repetidamente durante `ms` milissegundos, guarda o maior e o
menor valor e devolve a diferença. Essa diferença é a amplitude de pico a
pico, que representa o volume. Por que não ler uma vez só? Porque o sinal é
uma onda, e uma leitura isolada pode cair em qualquer ponto dela. Veja
[calibracao-sensor.md](calibracao-sensor.md).

## 5. Classificação e cor: `loop()` e `transicaoCor()`

A cada ciclo, o `loop()` mede a amplitude (50 ms) e classifica:

- abaixo de `LIMIAR_MEDIO` (100): verde, ruído baixo;
- de `LIMIAR_MEDIO` até `LIMIAR_ALTO` (400): amarelo, ruído médio;
- a partir de `LIMIAR_ALTO`: vermelho, ruído alto.

Se a cor mudou, `transicaoCor()` pinta os LEDs um a um, criando um efeito
suave. Se a cor é a mesma, nada é refeito.

## 6. Envio: `enviarDadosHTTP()`

Monta o JSON com a sala e a amplitude, envia o POST e imprime o código de
resposta. O `loop()` só chama essa função quando passaram 5 segundos desde o
último envio (controle por `millis()`), então a medição e o LED continuam
funcionando entre os envios.

## 7. Resumo

O projeto reúne quatro partes de um sistema IoT: sensoriamento (som),
processamento local (amplitude e cores), visualização (LEDs) e comunicação
(Wi-Fi e HTTP).
