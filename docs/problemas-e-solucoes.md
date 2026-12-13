# Problemas e soluções

Problemas reais encontrados durante o desenvolvimento, com causa e solução.
O contexto dia a dia está no [diário de bordo](diario-de-bordo.md).

| Problema | Causa | Solução |
|----------|-------|---------|
| Dados do ESP32 pararam de chegar ao backend (24-25/09) | Endereço IP do servidor no código estava errado | Usar o IP atual do computador que roda o servidor. O IP muda conforme a rede, então confira antes de cada teste |
| Arduino IDE não reconhecia a placa (29/09) | Faltava o driver CH34x | Instalar o driver CH34x e reiniciar a IDE |
| PlatformIO acusava bibliotecas não instaladas (30/09-01/10) | Instalação da extensão com resíduos de arquivos | Remover a extensão do VS Code, apagar os arquivos residuais, reinstalar e reconfigurar. O código rodou sem alterações |
| ESP32 sem acesso aos testes (07-09/10) | Chave do armário com os materiais foi perdida | Esperar a chave ser encontrada. Lição: planejar um dia de folga no cronograma para imprevistos de logística |
| Erro HTTP na primeira integração real (09/10) | Divergência entre o código do ESP32 e o do banco de dados da equipe de back-end | Ajuste conjunto entre as duas equipes |
| Sensor de som e LED sem resposta (13-22/10) | Pinos ligados de forma incorreta na placa de expansão do ESP32 | Refazer a montagem do zero, testando cada componente com um código separado. O sensor funcionou ao corrigir a pinagem |
| LED RGB misturando várias cores (23/10) | Configuração dos pinos no código | Ajustar o código para acender uma cor por vez |
| LED mudando de cor sozinho em silêncio | Leitura analógica instantânea de um sinal alternado | Medir a amplitude de pico a pico em uma janela curta. Veja [calibracao-sensor.md](calibracao-sensor.md) |
| Só 9 dos 24 LEDs do anel acendiam (26/11-01/12) | Provável dano físico no componente, amassado no transporte | Ver detalhes abaixo |

## O caso dos 9 LEDs

Hipóteses levantadas durante a investigação:

1. **Alimentação.** 24 LEDs WS2812 chegam a ~1,4 A com todos em branco. A
   porta USB do ESP32 pode não sustentar isso, então o ideal é uma fonte
   externa de 5 V com GND em comum com o ESP32.
2. **Sinal de dados.** O FastLED depende de temporização precisa, e o Wi-Fi
   do ESP32 pode interferir. Opções: `#define FASTLED_ALLOW_INTERRUPTS 0`
   antes dos `#include`, e um resistor de 330 a 470 ohms na linha de dados.
3. **Defeito do componente.** O anel chegou amassado.

O que aconteceu: o orientador mediu com multímetro e encontrou corrente
passando pelos LEDs que não acendiam. Foram escritos vários códigos novos,
inclusive só de teste, e nenhum acendeu todos os LEDs. A conclusão foi que a
causa é provavelmente o próprio anel e não o firmware. Se você montar o
projeto, teste o anel com um sketch simples (`fill_solid` em branco) antes de
investigar o código.
