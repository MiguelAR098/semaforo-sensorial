# 🚦 Semáforo Sensorial

Um semáforo de ruído para salas de aula, feito com ESP32, sensor de som e
LED RGB endereçável, com peças impressas em 3D. O sistema mede o nível de
ruído do ambiente em tempo real e traduz essa informação em cores — como
um semáforo — ajudando a manter o ambiente mais confortável e previsível,
especialmente para estudantes neurodivergentes (com foco em alunos com TEA).

> Projeto desenvolvido durante a bolsa técnica do **COMPET-MedioTec**,
> como parte da equipe de **Hardware**, entre setembro e dezembro de 2025.

## Sobre o projeto

O projeto nasceu da necessidade de tornar o nível de ruído de uma sala de
aula visível e compreensível para todos, de forma simples e intuitiva.
Um sensor de som capta a intensidade sonora do ambiente e um anel de LEDs
RGB muda de cor conforme o nível captado — funcionando como um sinal
visual imediato de "quão barulhenta" a sala está no momento.

Além do dispositivo físico instalado na sala, os dados também são
enviados para um backend, permitindo o acompanhamento remoto e a análise
histórica dos níveis de ruído por sala e por turno.

O projeto foi dividido em três frentes de trabalho: **Front-end**,
**Back-end** e **Hardware**. Este repositório documenta o trabalho da
equipe de Hardware — responsável pela montagem do circuito eletrônico,
pelo firmware do ESP32 e pela integração com o backend.

## Como funciona

```
[Sensor de som] → [ESP32] → mede o nível de ruído → define a cor do LED
                                     │
                                     └──► envia os dados via HTTP/JSON
                                              │
                                              ▼
                                     [Backend / Dashboard]
```

| Zona            | Cor (protótipo final) | Cor (versão mock/dB) |
|-----------------|------------------------|------------------------|
| Ruído baixo      | 🟢 Verde                | 🟢 Verde (≤ 50 dB)     |
| Ruído médio      | 🟡 Amarelo              | 🔵 Azul (≤ 65 dB)      |
| Ruído alto       | 🔴 Vermelho             | 🌸 Rosa (> 65 dB)      |

As transições de cor são animadas (fade / troca gradual entre LEDs), e o
sistema também exibe uma animação de "carregando" enquanto conecta ao Wi-Fi.

## Hardware utilizado

- **ESP32** (com placa de expansão + protoboard de 400 furos)
- **Sensor de som HW-485** (usado no protótipo final montado e apresentado)
- **Microfone INMP441** (planejado para uma versão com leitura de dB
  calibrada — os componentes não chegaram a tempo do protótipo final)
- **Anel de LED RGB endereçável WS2812B** (24 LEDs, biblioteca FastLED)
- **Estrutura impressa em 3D**, com fechaduras de acrílico

## Estrutura do repositório

```
semaforo-sensorial/
├── firmware/
│   ├── prototipo-final/       # código que rodou no protótipo apresentado (HW-485 + WS2812B)
│   └── mock-simulacao/        # primeira versão, com dados de dB simulados (mock)
├── backend-simulado/          # backend em Flask + dashboard, usado nos testes de integração
├── backend-teste-node/        # backend de teste em Node/Express com o contrato final da API
└── docs/
    ├── diario-de-bordo.md         # diário de desenvolvimento, dia a dia
    ├── explicacao-do-codigo.md    # o código explicado passo a passo + ligações do circuito
    ├── calibracao-sensor.md       # como calibrar o HW-485 e por que usar pico a pico
    ├── comunicacao-http-esp32.md  # contrato da API e como o ESP32 envia os dados
    ├── evolucao-do-firmware.md    # como o código evoluiu, etapa por etapa
    └── problemas-e-solucoes.md    # problemas reais, causas e soluções
```

### `firmware/prototipo-final`

Versão que efetivamente foi montada e demonstrada ao professor orientador.
Lê o sensor HW-485 de forma analógica, calcula a amplitude de pico a pico
do sinal e usa esse valor para decidir a cor do LED (três zonas: verde,
amarelo, vermelho) e para enviá-lo ao backend via HTTP.

### `firmware/mock-simulacao`

Primeira versão do firmware, escrita antes da chegada dos componentes
físicos. Gera valores de dB simulados para validar a comunicação
ESP32 → Backend desde o início do projeto. Não foi o código usado no
protótipo final, mas foi essencial para destravar o desenvolvimento
enquanto as peças não chegavam — fica registrada aqui como parte do
processo.

### `backend-simulado`

Um backend simples em Flask, criado pela equipe de Hardware para simular
o recebimento dos dados do ESP32 antes de integrar com o backend real do
projeto (desenvolvido pela equipe de Back-end em Node.js). Inclui um
dashboard web simples que mostra o histórico de leituras por sala.

## ⚠️ Antes de subir ao GitHub / usar o firmware

Os arquivos `.ino` deste repositório já estão com as credenciais de Wi-Fi
e o endereço do backend **substituídos por placeholders**
(`SEU_WIFI_SSID`, `SUA_SENHA_WIFI`, `IP_DO_SEU_BACKEND`). Configure-os com
os dados da sua própria rede antes de compilar — e nunca faça commit de
senhas reais em um repositório público.

## Limitações conhecidas / próximos passos

- O valor enviado como `"decibeis"` no protótipo final é, na prática, uma
  **amplitude de pico a pico relativa** do sinal do sensor HW-485, e não
  um valor de decibéis calibrado — o cálculo de dB real (a partir do
  microfone INMP441) ficou como pendência em aberto.
- Os limiares de cor (`LIMIAR_MEDIO`, `LIMIAR_ALTO`) precisam ser
  recalibrados para cada ambiente/sala.
- O anel de LED WS2812 usado no protótipo teve parte dos LEDs danificada
  no transporte (9 de 24 acendendo) — o problema foi identificado como
  provavelmente físico/no componente, e não no firmware.
- A pinagem definitiva do microfone INMP441 (via I2S) nunca chegou a ser
  implementada, pois o componente não foi entregue a tempo.

## Documentação

- [Explicação do código e ligações do circuito](docs/explicacao-do-codigo.md)
- [Calibração do sensor](docs/calibracao-sensor.md)
- [Comunicação HTTP com o backend](docs/comunicacao-http-esp32.md)
- [Evolução do firmware](docs/evolucao-do-firmware.md)
- [Problemas e soluções](docs/problemas-e-solucoes.md)

## Diário de bordo

O processo completo de desenvolvimento — decisões técnicas, problemas
enfrentados e como foram resolvidos — está registrado dia a dia em
[`docs/diario-de-bordo.md`](docs/diario-de-bordo.md).

## Competências desenvolvidas

Ao longo do projeto foram desenvolvidas competências técnicas em
eletrônica, programação embarcada, integração de sistemas (HTTP/JSON) e
coleta/organização de dados, além de habilidades interpessoais como
comunicação, trabalho em equipe, responsabilidade e resolução de
problemas sob restrição de tempo e recursos.

## Contexto

> "Desenvolvi um semáforo sensorial que detecta níveis de ruído em salas
> de aula usando ESP32 e partes impressas em 3D. O projeto reforçou minhas
> habilidades em programação embarcada, integração de sensores e
> prototipagem, além de reforçar acessibilidade e bem-estar de estudantes
> neurodivergentes."

Projeto desenvolvido como parte da bolsa técnica **COMPET-MedioTec**, com
dedicação de 12h semanais ao longo de 3 meses, em parceria com as equipes
de Front-end e Back-end do projeto.

## Licença

Este projeto está sob a licença MIT — veja [`LICENSE`](LICENSE) para mais
detalhes. Sinta-se à vontade para ajustar conforme preferir.
