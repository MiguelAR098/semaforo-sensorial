# Versão mock / simulação

Esta pasta guarda a **primeira versão** do firmware do semáforo sensorial,
escrita em setembro/2025, antes de os componentes físicos (LED WS2812 e
microfone INMP441) chegarem à escola.

Como o hardware definitivo ainda não estava disponível, o valor de dB era
gerado artificialmente pela função `generateMockDB()`, apenas para validar
se a comunicação `ESP32 → Backend (HTTP/JSON)` estava funcionando de ponta a
ponta. Ela foi usada em conjunto com o [backend simulado em Flask](../../backend-simulado)
para os primeiros testes de integração.

Esse código **não foi o que rodou no protótipo apresentado ao professor
orientador** — ele fica aqui só como registro histórico do processo. A
versão que efetivamente funcionou com o sensor de som HW-485 e o LED RGB
WS2812 está em [`firmware/prototipo-final`](../prototipo-final).

Pendências que ficaram em aberto nesta versão (ver diário de bordo):

- Pinagem definitiva do microfone INMP441 via I2S.
- Definição de uma fórmula real de cálculo de dB a partir do sinal do
  microfone (o protótipo final usou amplitude relativa do HW-485, e não
  decibéis calibrados — ver limitações no README principal).
