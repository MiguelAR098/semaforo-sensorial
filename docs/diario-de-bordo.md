# Diário de bordo — Equipe de Hardware

Este diário reúne os registros individuais feitos ao longo da bolsa técnica
do projeto **COMPET-MedioTec — Semáforo Sensorial**, de setembro a dezembro
de 2025, cobrindo desde a formação das equipes até a apresentação do
protótipo funcional ao professor orientador.

> Nota: a entrada originalmente datada como "26/06/2025" foi mantida com a
> data como registrada nas anotações originais, mas pelo conteúdo e pelo dia
> da semana (sexta-feira, entre as entradas de 25/09 e 29/09) tudo indica
> que se trata de um erro de digitação para **26/09/2025** — foi posicionada
> aqui na ordem cronológica correspondente.

---

## Setembro 2025

### 19/09 — Sexta-feira — Formação das equipes

Hoje foi feita a divisão das equipes do projeto COMPET-MEDIOTEC em três áreas: Front-end, Back-end e Hardware. Essa divisão vai ajudar a organizar melhor as tarefas de cada grupo, mas todos continuam podendo se ajudar quando for necessário. Fiquei na equipe de Hardware, e a nossa principal tarefa será montar o circuito eletrônico e também fazer com que o ESP32 consiga se comunicar com o sistema feito pela equipe de Back-end. Para isso, vamos usar algum tipo de comunicação via HTTP ou MQTT, para que os dados do ESP32 possam ser enviados e usados no sistema. Como hoje eu ainda não estava com o ESP32 em mãos, aproveitei o tempo para pesquisar como funciona essa comunicação e como posso fazer isso no código. Vi alguns exemplos e estudei as formas de usar esses protocolos com o ESP32, para já estar preparado quando for possível começar a parte prática.

### 22/09 — Segunda-feira — Simulação no Wokwi e primeiro backend em Python

Hoje eu ainda não consegui pegar o ESP32, então continuei pesquisando sobre a comunicação entre o microcontrolador e o Back-end. Além disso, resolvi montar uma simulação do circuito no site Wokwi, para visualizar melhor como a montagem funcionaria na prática. No simulador, consegui adicionar e testar o LED RGB WS2812, mas o circuito acabou ficando incompleto, pois o Wokwi não possui sensor de som ou microfone, que são componentes importantes para o nosso projeto. Mesmo assim, a simulação foi útil para entender melhor como conectar e controlar o LED com o ESP32. Também aproveitei o tempo para criar um Back-end simples em Python, com o objetivo de simular o recebimento de dados enviados pelo ESP32. Isso me ajudou a entender melhor como funciona a comunicação entre o hardware e o servidor, o que será importante na hora de fazer a integração real com a equipe de Back-end.

### 23/09 — Terça-feira — Primeiro código no ESP32 (com dados mock)

Hoje finalmente consegui pegar o ESP32, então, com base nos conhecimentos que adquiri nos últimos dias e nas conversas com os colegas da equipe de Back-end, comecei a desenvolver o código para o microcontrolador. Como ainda não estamos com os componentes de hardware (o LED RGB WS2812 e o microfone INMP441), que já foram encomendados mas ainda não chegaram, decidi simular o funcionamento do LED. Para isso, criei um código no ESP32 que gera valores aleatórios usando a função mock, como se fossem os dados reais do LED. Além disso, desenvolvi um Back-end simples em Python, utilizando a biblioteca Flask, para testar se os dados estavam sendo enviados e recebidos corretamente. O teste funcionou como esperado, mostrando que a comunicação entre o ESP32 e o servidor está acontecendo com sucesso. Amanhã pretendo continuar trabalhando nesse código, melhorando sua estrutura e preparando-o para quando os componentes reais chegarem.

### 24/09 — Quarta-feira — Bug de comunicação

Hoje, ao testar novamente o código que desenvolvi anteriormente para o ESP32, percebi que os dados não estavam mais sendo recebidos pelo Back-end. Achei estranho, pois no dia anterior tudo estava funcionando normalmente. Comecei a pesquisar possíveis causas do problema, e uma das soluções mais apontadas era a possibilidade de o endereço IP no código estar incorreto. No entanto, acabei ignorando essa hipótese inicialmente e continuei tentando outras soluções para resolver o erro. Depois de algum tempo sem sucesso, decidi pausar essa parte do trabalho e fui ajudar minha equipe em outras tarefas relacionadas ao projeto.

### 25/09 — Quinta-feira — IP incorreto identificado

Hoje tentei mais uma vez resolver o problema no código que impedia o envio de dados do ESP32 para o Back-end. Descobri que o erro era exatamente o que já havia sido apontado ontem: o endereço IP estava incorreto. Corrigi o código, substituindo o IP antigo pelo endereço IP do computador que estou utilizando para rodar o servidor, e a comunicação voltou a funcionar normalmente. Além disso, aproveitei para fazer algumas melhorias no código, tanto na sketch do ESP32 quanto no Back-end em Python, para deixá-los mais organizados e fáceis de entender.

### 26/09 — Sexta-feira — Simulação do microfone INMP441

Como eu já tinha conseguido implementar o LED RGB WS2812 de forma simulada, hoje decidi avançar na simulação e implementar também o microfone INMP441 no código, mesmo sem ter o componente físico em mãos ainda. Tentei programar a captação de som da forma mais precisa possível, baseado nas documentações e exemplos que encontrei, mas só poderei ter certeza do funcionamento correto quando o componente real chegar. Apesar disso, o código funcionou bem na simulação e os dados simulados do microfone também foram enviados com sucesso para o Back-end. Isso mostra que a comunicação entre o ESP32 e o servidor continua funcionando corretamente.

### 29/09 — Segunda-feira — Registro de data, hora e sala

Com o código principal do projeto já finalizado e funcionando corretamente, decidi adicionar algumas funcionalidades extras que podem ser úteis para a equipe do Back-end. As novas implementações incluem o registro automático da data, hora e identificação da sala onde o dispositivo está instalado, permitindo um controle mais completo e preciso das informações coletadas. Após atualizar o código com essas novas funcionalidades, o Arduino IDE apresentou um erro relacionado ao hardware. Pesquisando sobre o problema, descobri que era necessário instalar o driver CH34x para o reconhecimento correto do dispositivo. Depois de realizar a instalação e reiniciar o IDE, o código foi compilado e executado com sucesso, incorporando todas as novas implementações.

### 30/09 — Terça-feira — Migração para VS Code + PlatformIO

Hoje realizei algumas pequenas melhorias e reorganizações no código. Recebi uma sugestão do meu professor orientador para utilizar uma IDE diferente. Até o momento, venho desenvolvendo o projeto no Arduino IDE, que é o ambiente mais comum para programação de microcontroladores como o Arduino e o ESP32. No entanto, ele recomendou a migração para o Visual Studio Code com a extensão PlatformIO, por oferecer um ambiente mais completo e prático, com diversas funcionalidades adicionais. Seguindo sua orientação, realizei a instalação e configuração da extensão. Entretanto, ao inserir o código no novo ambiente, o IntelliSense passou a indicar diversos erros relacionados às bibliotecas utilizadas, informando que não estavam instaladas, mesmo após eu tê-las baixado corretamente na nova IDE. Pesquisei possíveis soluções e tentei adaptar o código, mas, até o momento, não consegui resolver o problema.

---

## Outubro 2025

### 01/10 — Quarta-feira — PlatformIO resolvido

Hoje tentei novamente resolver o problema encontrado ontem, mas inicialmente obtive o mesmo resultado: nenhuma melhoria. Diante disso, decidi reinstalar completamente a extensão PlatformIO. Além de removê-la do Visual Studio Code, também apaguei todos os arquivos residuais que haviam sido salvos no computador. Em seguida, realizei uma nova instalação, refiz as configurações e efetuei as adaptações necessárias. Após inserir o código novamente na IDE, o projeto funcionou corretamente, exatamente como ocorria no Arduino IDE, sem a necessidade de alterações adicionais no código. Percebi que o uso do PlatformIO dentro do VS Code oferece uma experiência de desenvolvimento muito mais prática e organizada. Como já estou acostumado a utilizar o VS Code em outros projetos, considero que essa integração se tornou a melhor opção para programar o ESP32.

### 02/10 — Quinta-feira — Código mock finalizado + dashboard

Hoje finalizei o desenvolvimento do código. Utilizando dados simulados (mock), consegui validar o funcionamento completo da aplicação: o ESP32 está enviando informações corretamente para o Back-end simulado, e este, por sua vez, está recebendo os dados sem falhas. Além disso, desenvolvi uma dashboard simples para facilitar a visualização e o acompanhamento das informações transmitidas. O próximo passo será alinhar com a equipe de Back-end a realização de testes utilizando o servidor real, a fim de confirmar o funcionamento do código do ESP32 em um ambiente integrado.

### 03/10 — Sexta-feira — Pendências mapeadas

Hoje, boa parte da equipe de Back-end não pôde comparecer, então aproveitei o tempo para revisar o código em busca de possíveis melhorias. Durante essa revisão, percebi que ainda faltavam alguns elementos importantes, como a definição da pinagem do microfone INMP441 e a implementação do cálculo dos decibéis. Esses ajustes serão realizados assim que os componentes físicos chegarem, o que está previsto para a próxima semana. No momento, o foco principal permanece em testar a integração do código com o Back-end, garantindo que a comunicação entre o ESP32 e o servidor funcione corretamente.

### 06/10 — Segunda-feira — Apoio à modelagem 3D

Hoje a equipe de Back-end não esteve presente, e como não há mais ajustes a serem feitos no meu código até que possamos testá-lo com o banco de dados deles, aproveitei o tempo para auxiliar o restante da equipe que está trabalhando na modelagem 3D do projeto. Eles já finalizaram o planejamento da base onde o ESP32 será instalado e realizaram a impressão 3D da estrutura. Para deixar o projeto com um visual mais limpo e profissional, foram adicionadas fechaduras de acrílico à estrutura. Agora, a próxima etapa será realizar os furos necessários para a passagem dos fios e a instalação dos componentes que serão conectados ao ESP32.

### 07/10 — Terça-feira — Chaves dos armários perdidas

Hoje consegui obter o endereço IP do Back-end com um dos integrantes da equipe, o que possibilitaria iniciar os testes de comunicação com o servidor. No entanto, houve um problema de logística na escola: as chaves dos armários onde são guardados os materiais do Espaço Cria foram perdidas, e o ESP32 estava entre esses equipamentos. Dessa forma, não foi possível realizar os testes planejados. Aproveitei o restante do tempo para acompanhar minha equipe de modelagem 3D, auxiliando na resolução de algumas pendências relacionadas à estrutura física do projeto.

### 08/10 — Quarta-feira — Ainda sem acesso ao ESP32

Mesmo após um dia de buscas, a chave dos armários ainda não foi encontrada, o que continua impossibilitando o acesso ao ESP32 e, consequentemente, qualquer avanço relacionado ao código. Essa situação tem gerado atraso nas atividades de teste e integração, tornando essencial que a chave seja localizada o quanto antes para evitar novos contratempos no cronograma do projeto.

### 09/10 — Quinta-feira — Integração real com o Back-end

Finalmente, a chave dos armários foi encontrada, e toda a equipe de Back-end esteve presente hoje. Com isso, consegui novamente o endereço IP do computador utilizado por eles para realizar os testes de comunicação. Durante a execução inicial, ocorreu um erro de HTTP, indicando que o problema estava relacionado ao código do banco de dados da equipe. Após alguns ajustes realizados em conjunto, o ESP32 passou a enviar os dados corretamente, e o banco de dados conseguiu recebê-los com sucesso. Ainda serão necessários pequenos ajustes para otimizar o funcionamento geral do sistema, mas a integração principal já está funcionando conforme o esperado.

### 10/10 — Sexta-feira — Dia parado

Hoje a equipe de Back-end não compareceu, o que impossibilitou a realização de novos testes e revisões no código. Diante disso, não houve muito progresso possível nas atividades do dia, já que o próximo passo depende diretamente da integração com o servidor deles.

### 13/10 — Segunda-feira — Início da montagem física (HW-485)

Nosso professor orientador solicitou que fosse desenvolvido um protótipo funcional utilizando os materiais disponíveis no Espaço Cria, já que os componentes encomendados ainda não chegaram. Diante disso, iniciei a montagem do circuito utilizando uma ESP32 conectada a uma placa de expansão, uma protoboard de 400 furos, um LED RGB e um sensor de som HW-485. No início, encontrei certa dificuldade na montagem, pois ainda não havia utilizado a placa de expansão com a ESP32. Após algumas pesquisas, consegui compreender melhor o funcionamento e concluir a montagem corretamente. Em seguida, adaptei o código para integrar o LED e o sensor de som, porém o sensor começou a gerar valores aleatórios e o LED não apresentava mudança de cor. Tentei identificar e corrigir o problema, mas não obtive sucesso. Além disso, em determinado momento, a ESP32 deixou de receber novos códigos, exibindo um erro incomum durante o upload. Diante disso, decidi encerrar os testes por hoje e retomar a solução do problema amanhã.

### 14/10 — Terça-feira — Sensor funcionando, LED ainda não

Hoje continuei tentando solucionar os problemas identificados no circuito. Após diversas tentativas, consegui fazer com que o sensor de som HW-485 funcionasse corretamente. No entanto, o LED RGB ainda não está apresentando mudança de cor. Realizei a substituição por outro LED RGB, mas o comportamento permaneceu o mesmo. Acredito que o problema não esteja no código, pois fiz várias alterações e até pedi assistência a uma Inteligência Artificial, mas o resultado continuou inalterado. Suspeito que a falha esteja na montagem do circuito, especialmente por ainda não ter muita experiência com o uso da placa de expansão da ESP32. Pretendo realizar novas pesquisas e verificações para identificar se há algum erro na conexão dos pinos ou na forma de ligação dos componentes.

### 20/10 — Segunda-feira — Sem sucesso, novo plano para amanhã

Hoje continuei tentando refazer as conexões do circuito, mas, mesmo após diversas tentativas, não obtive nenhum resultado satisfatório. Permaneci realizando testes por um bom tempo, porém sem sucesso, até decidir interromper para evitar retrabalho desnecessário. Para amanhã, pretendo montar circuitos e códigos separados para cada componente, com o objetivo de identificar a origem do problema e verificar se a falha está relacionada ao LED RGB, ao sensor de som HW-485 ou à própria montagem na placa de expansão da ESP32.

### 22/10 — Quarta-feira — Causa raiz encontrada: pinagem incorreta

Hoje decidi refazer toda a montagem e o código do circuito do zero. Comecei desenvolvendo um código específico apenas para o sensor de som HW-485 e realizei uma nova configuração de conexões na placa de ensaio da ESP32. Após os ajustes, testei o sensor e, desta vez, ele funcionou corretamente. Com isso, descobri que o problema estava, na verdade, na montagem incorreta dos pinos, o que havia comprometido o funcionamento nas tentativas anteriores. Para amanhã, pretendo incluir o LED RGB no circuito e realizar novos testes para verificar se ele também funcionará adequadamente com as correções realizadas.

### 23/10 — Quinta-feira — Apresentação do protótipo ao orientador

Hoje foi o dia da apresentação do protótipo para o professor orientador. Pela manhã, finalizei a montagem do circuito adicionando o LED RGB, que finalmente funcionou corretamente. No entanto, inicialmente o LED apresentava mistura de várias cores simultaneamente, o que indicava um problema na configuração dos pinos. Após algumas pesquisas e ajustes no código, consegui fazer com que ele acendesse apenas uma cor por vez, conforme o esperado. No período da tarde, eu e minha equipe realizamos a apresentação do protótipo, e tudo ocorreu conforme o planejado. O próximo passo agora será produzir um vídeo de apresentação do projeto e aguardar a chegada das peças oficiais do circuito para dar continuidade ao desenvolvimento.

### 27/10 — Segunda-feira — Gravação do vídeo de apresentação

Hoje iniciamos a produção dos vídeos de apresentação do projeto. Gravei a minha parte juntamente com a minha equipe, apresentando os objetivos do hardware e os componentes que serão utilizados no desenvolvimento. Agora, resta apenas realizar a edição do vídeo e enviá-lo para finalização da atividade. No momento, não há muito mais a ser feito, já que estamos aguardando a chegada dos materiais encomendados para dar continuidade às próximas etapas do projeto.

---

## Novembro 2025

### 25/11 — Terça-feira — Chegada do LED WS2812 definitivo

Após quase um mês de espera, parte dos materiais finalmente chegou. Recebi o LED RGB WS2812, que veio levemente amassado, mas espero que esteja funcionando corretamente. No entanto, o microfone INMP441 ainda não foi entregue, então o professor orientador solicitou que continuássemos utilizando o sensor de som HW-485 por enquanto. O primeiro passo do dia foi realizar a soldagem dos terminais do LED RGB WS2812. Pedi auxílio a um professor para executar o processo, porém a soldagem ainda não foi finalizada, então aguardarei até amanhã para que ele conclua o restante. Enquanto isso, minha equipe iniciou a perfuração da estrutura do protótipo para permitir o encaixe do novo LED RGB. Amanhã, assim que a soldagem estiver concluída, irei testar o LED RGB WS2812 para verificar seu funcionamento e dar continuidade aos ajustes no circuito.

### 26/11 — Quarta-feira — Soldagem concluída, anel parcialmente danificado

Hoje foi concluída a soldagem do LED RGB WS2812. Em seguida, medi o comprimento dos jumpers para garantir que ficassem no tamanho adequado dentro do protótipo, evitando fios excessivamente longos ou curtos. Com tudo preparado, utilizei um código de teste que acende os LEDs em uma animação circular. O anel funcionou, porém apenas 9 LEDs chegaram a acender, indicando que o amassado na peça realmente danificou parte dos LEDs internos. Apesar disso, o componente ainda é utilizável e ficou visualmente bem integrado ao protótipo. O professor orientador irá verificar se ainda há passagem de corrente nos LEDs que não funcionaram, para avaliar a possibilidade de recuperação. Enquanto isso, seguirei com a adaptação do código para integração completa do LED RGB WS2812 no projeto.

### 27/11 — Quinta-feira — Animações de transição e carregamento

Dediquei o dia exclusivamente a adaptar o código e realizar algumas correções. Inicialmente implementei uma lógica simples para que o LED RGB WS2812 mudasse de cor de forma imediata. Porém, tive a ideia de adicionar animações para tornar o projeto mais dinâmico e visualmente interessante. Agora, ao ligar o sistema, enquanto o ESP32 se conecta ao Wi-Fi, os LEDs exibem uma animação no estilo de uma "bolinha de carregamento". Além disso, também criei uma animação para a transição entre as cores conforme o nível de ruído muda. Acredito que o uso desse LED trouxe uma aparência muito mais moderna e agradável ao protótipo. Resta agora o professor orientador analisar o LED diretamente para verificar o problema que estávamos observando.

---

## Dezembro 2025

### 01/12 — Segunda-feira — Encerramento das atividades da equipe de hardware

Hoje revisei completamente o código e consegui deixar o sensor de som HW-485 muito mais preciso. Ele ainda apresenta um pequeno delay às vezes, mas isso é esperado, já que precisa enviar dados para o backend, no geral, está funcionando perfeitamente. Sobre o LED RGB WS2812, o professor fez um teste com o multímetro e constatou que estava passando corrente nos LEDs que deveriam estar desligados. Ele levantou a hipótese de que o problema seria no código, então fiz vários testes, inclusive códigos completamente novos, e nenhum acendeu todos os LEDs. Com isso, concluí que o problema do LED é provavelmente mais específico, possivelmente relacionado ao próprio componente, e não ao código. Apesar dos atrasos e testes, tudo acabou dando certo. Conseguimos finalizar todas as etapas da equipe de hardware, mesmo com os obstáculos no caminho.
