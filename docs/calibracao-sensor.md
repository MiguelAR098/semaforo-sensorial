# Calibração do sensor de som HW-485

Este guia reúne o que foi aprendido ao calibrar o sensor HW-485 usando a
saída analógica (`AO`) do módulo, ligada ao GPIO 34 do ESP32.

## O problema inicial: LED mudando de cor sozinho

A primeira versão lia o sensor com um único `analogRead()` por ciclo e
comparava esse valor com limiares fixos (650, 750 e 1000). O resultado era
um LED trocando de cor o tempo todo, mesmo com a sala em silêncio.

A causa: a saída do sensor é um sinal de áudio, uma onda que oscila em torno
de um nível central (offset DC). Uma leitura instantânea cai em um ponto
qualquer dessa onda, então o valor varia muito entre duas leituras seguidas,
independentemente do volume real.

## A solução: amplitude de pico a pico

Em vez de uma leitura isolada, o firmware amostra o pino durante uma janela
curta (50 ms no protótipo final), guarda o maior e o menor valor lidos e usa
a diferença entre eles:

```cpp
amplitude = valorMaximo - valorMinimo;
```

Em silêncio a amplitude fica perto de zero; quanto maior o barulho, maior a
diferença entre pico e vale. É a função `medirAmplitudeDePico()` do
[firmware final](../firmware/prototipo-final/prototipo-final.ino).

## Limiares

| Versão                          | Grandeza           | Cortes               |
|---------------------------------|--------------------|----------------------|
| Primeira (leitura instantânea)  | valor bruto do ADC | 650 / 750 / 1000     |
| Protótipo final                 | amplitude pico a pico | `LIMIAR_MEDIO = 100`, `LIMIAR_ALTO = 400` |

Regra usada no protótipo final, com apenas dois pontos de corte:

- Amplitude `< LIMIAR_MEDIO`: verde (ruído baixo)
- `LIMIAR_MEDIO <= amplitude < LIMIAR_ALTO`: amarelo (ruído médio)
- Amplitude `>= LIMIAR_ALTO`: vermelho (ruído alto)

Os valores 100 e 400 são ponto de partida. Cada sala e cada módulo se
comportam de um jeito, então calibre no ambiente real.

## Passo a passo

1. **Ajuste físico.** O módulo tem um potenciômetro azul. Ele atua mais na
   saída digital (`DO`), mas também influencia o ganho geral. Ajuste até que,
   em silêncio, a leitura não fique em zero nem saturada.
2. **Abra o Monitor Serial** a 115200 baud. O firmware imprime
   `Amplitude de Pico (Volume): <valor>` a cada ciclo.
3. **Meça três situações** e anote os valores:
   - silêncio na sala (piso de ruído);
   - conversa normal;
   - palmas ou voz alta.
4. **Defina os cortes.** `LIMIAR_MEDIO` um pouco acima do máximo visto em
   silêncio; `LIMIAR_ALTO` um pouco abaixo do menor valor que você considera
   "barulho alto".
5. **Teste de novo** com a sala em uso real e ajuste se necessário.

## Limitações

- O valor não é decibel calibrado. É uma grandeza relativa de volume. Por
  isso o campo `decibeis` do JSON enviado ao backend deve ser lido como
  "amplitude", e comparações entre salas ou módulos diferentes pedem
  calibração própria. Medir dB de verdade exigiria um microfone com resposta
  conhecida (como o INMP441, que não chegou a tempo) e um medidor de
  referência.
- **Sons agudos aparecem mais fortes que graves.** Microfones baratos de
  eletreto respondem melhor a médias e altas frequências. Além disso, uma
  janela curta de 50 ms pode não capturar pico e vale de um som muito grave:
  um tom de 20 Hz leva 50 ms para completar um único ciclo. Se a janela
  começar no meio do ciclo, a amplitude sai subestimada. Teste os limiares
  com sons de frequências diferentes, não só com a percepção de volume.
