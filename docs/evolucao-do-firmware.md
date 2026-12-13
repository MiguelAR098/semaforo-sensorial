# Evolução do firmware

Como o código do protótipo foi construído, em ordem. O desenvolvimento foi
feito de forma incremental, cada etapa acrescentando uma funcionalidade ao
código da etapa anterior.

## Fase 1 — Simulação (setembro/2025)

Antes de o hardware chegar, o ESP32 gerava valores de dB aleatórios (mock) e
enviava ao backend simulado. Código em
[`firmware/mock-simulacao`](../firmware/mock-simulacao) e
[`backend-simulado`](../backend-simulado).

## Fase 2 — Protótipo físico (outubro-dezembro/2025)

Com os materiais do Espaço Cria (ESP32, sensor HW-485 e anel WS2812), o
firmware foi reconstruído em etapas:

| Etapa | O que foi acrescentado |
|-------|------------------------|
| 1 | Leitura do sensor HW-485 e anel de 24 LEDs que muda de cor em três níveis: verde (baixo), amarelo (médio), vermelho (alto) |
| 2 | Envio dos dados por HTTP (JSON via POST) ao backend |
| 3 | Animação de carregamento (bolinha azul girando) enquanto o ESP32 conecta ao Wi-Fi, e pisca verde ao conectar |
| 4 | Envio HTTP não-bloqueante, controlado por `millis()`, para o LED não travar durante a requisição |
| 5 | Valor da leitura impresso no Monitor Serial mesmo quando o envio HTTP falha |
| 6 | Troca da leitura instantânea por amplitude de pico a pico (corrige a oscilação de cor). Veja [calibracao-sensor.md](calibracao-sensor.md) |
| 7 | Integração com o backend real: novo endpoint, `id_sala`, header `x-api-key` e aceitação de qualquer resposta 2xx |

### Uma decisão de projeto: transição de cor

Em um dos testes, a transição LED por LED (`delay(10)` em cada LED) foi
identificada como causa de um atraso perceptível na mudança de cor. A
alternativa testada foi preencher todos os LEDs de uma vez com `fill_solid()`
e reduzir a janela de amostragem de 50 ms para 20 ms, o que deixa a resposta
quase instantânea. O protótipo final manteve a animação LED por LED por ser
mais agradável de ver (diário de 27/11), aceitando um pequeno atraso. Se a
prioridade for resposta imediata, esse é o ajuste a fazer.

## Mudança de contrato com o backend

| | Fase de testes | Integração final |
|---|----------------|------------------|
| Endpoint | `POST /api/dados-sensor` | `POST /leituras/esp` |
| Campo da sala | `salaId` | `id_sala` |
| Campo do volume | `decibeis` (inteiro) | `decibeis` (decimal com 2 casas) |
| Autenticação | nenhuma | header `x-api-key` |
| Sucesso | `200` | `201` (qualquer 2xx aceito) |

Detalhes em [comunicacao-http-esp32.md](comunicacao-http-esp32.md).
