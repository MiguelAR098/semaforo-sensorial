# Comunicação ESP32 → backend (HTTP)

O ESP32 envia a leitura de ruído ao backend com uma requisição HTTP POST a
cada 5 segundos. Este documento descreve o contrato usado na integração com
o backend real da equipe.

## Contrato final

```
POST http://IP_DO_BACKEND:3000/leituras/esp
Content-Type: application/json
x-api-key: SUA_CHAVE

{ "id_sala": 1, "decibeis": 123.00 }
```

- `id_sala`: inteiro que identifica a sala onde o dispositivo está.
- `decibeis`: número decimal com ponto (não vírgula). No protótipo é a
  amplitude de pico a pico do sensor (veja [calibracao-sensor.md](calibracao-sensor.md)).
- Resposta esperada: `201 Created`. O firmware trata qualquer 2xx como
  sucesso.
- O header `x-api-key` é uma chave interna para o backend aceitar só
  dispositivos autorizados. Não suba a chave real ao GitHub.

## Contrato antigo (primeiros testes)

Antes da integração, os testes usavam `POST /api/dados-sensor` com o corpo
`{ "salaId": 1, "decibeis": 123 }`, sem chave de API. O
[backend de teste](../backend-teste-node) aceita as duas rotas.

## Como o envio é feito no firmware

- `enviarDadosHTTP()` monta o JSON, abre a conexão com `HTTPClient`, envia o
  POST e imprime o código de resposta no Monitor Serial.
- O envio é controlado por `millis()` (`intervaloEnvio = 5000`) e não por
  `delay()`. Assim o loop continua medindo o ruído e atualizando o LED entre
  os envios.
- Se o Wi-Fi cair, o firmware reconecta mostrando a animação de carregamento.

## HTTP ou MQTT?

O plano do projeto previa HTTP ou MQTT, e o protótipo usou HTTP. HTTP é o
caminho mais direto para falar com um backend em Node.js e fácil de depurar
(basta olhar o código de resposta no Monitor Serial). MQTT seria uma
alternativa a avaliar se o número de salas crescesse: ele usa um broker,
mantém a conexão aberta e gasta menos por mensagem, o que combina com muitos
dispositivos enviando leituras pequenas e frequentes.
