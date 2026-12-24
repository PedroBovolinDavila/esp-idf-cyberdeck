# StarOS ✦ esp-idf-cyberdeck

Cyberdeck de bolso com um gato na abertura, um coelho no carrossel e um relógio de 24 horas. Escrito em C com ESP-IDF v5.4.4 para ESP32-S3. Funciona offline.

![Abertura, saudação, oito ícones, relógio e prévia de Tarot](docs/telas.png)

A galeria usa os pixels produzidos pelo firmware, ampliados com cores simuladas. A faixa amarela é física e ocupa as primeiras 16 linhas. O horário na galeria é ilustrativo.

## Montagem

O protótipo usa ESP32-S3 com 16 MB de flash e OLED I²C SSD1306 de 128 × 64. Confira a capacidade de flash da sua placa antes de usar estas configurações.

| Componente | Ligação |
| --- | --- |
| OLED SCL | GPIO 15 |
| OLED SDA | GPIO 16 |
| OLED VCC e GND | 3V3 e GND para módulo compatível com 3,3 V |
| Esquerda | GPIO 11 e GND |
| Direita | GPIO 12 e GND |
| Voltar | GPIO 13 e GND |
| OK | GPIO 14 e GND |

Os botões usam pull-up interno e debounce de 30 ms. O driver procura 0x3C e 0x3D. No protótipo, encontrou 0x3C. O RGB está desativado.

## Compilação e gravação no Linux

Instale o [ESP-IDF v5.4.4](https://docs.espressif.com/projects/esp-idf/en/v5.4.4/esp32s3/get-started/index.html) com as ferramentas para ESP32-S3. O exemplo usa Bash e o SDK em ~/esp/esp-idf. Se já tiver baixado o projeto, abra sua pasta e pule os dois primeiros comandos.

```bash
git clone https://github.com/PedroBovolinDavila/esp-idf-cyberdeck.git
cd esp-idf-cyberdeck
source ~/esp/esp-idf/export.sh
idf.py build
ls /dev/ttyACM* /dev/ttyUSB* 2>/dev/null
```

Confira a porta. A gravação substitui o firmware presente na placa. Para usar a primeira porta USB nativa, execute

```bash
idf.py -p /dev/ttyACM0 flash monitor
```

Saia com Ctrl + ]. Se aparecer `waiting for download`, solte BOOT e pressione EN. Confira a porta novamente após o reset. Se o OLED ficar apagado, verifique alimentação, terra comum, SDA e SCL. O firmware repete a busca pelo painel a cada segundo.

## Como usar

1. Aguarde quatro segundos ou pressione um botão para pular a abertura. Solte e pressione qualquer botão na saudação.
2. Use esquerda e direita no carrossel. Voltar retorna à saudação. O coração marca a posição atual.
3. Para abrir o relógio, pressione esquerda uma vez a partir de Cartinhas e depois OK.
4. No primeiro acesso, ajuste as horas com esquerda e direita. OK avança para minutos. Outro OK salva e zera os segundos. Voltar cancela o ajuste. Com o relógio aberto, OK permite corrigir e Voltar fecha.
5. A hora aparece no cabeçalho depois do ajuste. A contagem depende do tempo de funcionamento do ESP32. Reiniciar ou desligar apaga o ajuste. Não há sincronização de rede nem RTC externo.

Cartinhas, Nosso Tempo, Motivos, Bichinho Virtual, Jogos, Configurações e Tarot mostram prévias. OK ou Voltar fecha cada prévia.

## Onde personalizar

| Arquivo em main/ | Responsabilidade |
| --- | --- |
| board.h | Pinagem |
| drivers/buttons.c e drivers/oled.c | Entrada e comunicação I²C |
| main.c | Fila de eventos e atualização da tela |
| core/navigation.c | Fluxo entre telas |
| core/watch.c | Contagem de tempo e edição |
| ui/theme.c | Cabeçalho, estrelas e composição |
| ui/graphics.c | Fonte, números, formas e framebuffer de 1024 bytes |
| ui/assets.c e ui/icons.c | Personagens e desenhos individuais dos apps |
| ui/boot.c e ui/welcome.c | Carregamento, apelidos e balão |
| ui/menu.c e ui/watch.c | Carrossel, prévias e mostrador |

Para criar um aplicativo, adicione um valor antes de APP_COUNT em core/navigation.h, um nome em ui/menu.c e um desenho em ui/icons.c. Adapte o espaçamento dos indicadores ao aumentar a lista. Para abrir uma tela própria, siga o exemplo de WATCH em core/navigation.c e ui/theme.c.

A fonte aceita até 21 caracteres por linha em maiúsculas. Use ~ para Ã, @ para Õ e # para Ç. Preserve as linhas 0 a 15 para o cabeçalho.

## Testes e galeria

Execute na raiz com GCC. O teste de navegação e relógio roda sem a placa. Apenas a galeria requer Python 3 e Pillow.

```bash
sh tests/run.sh
cc -Imain/core -Imain/ui tests/gallery.c main/ui/*.c -o build/gallery
build/gallery | python3 tests/gallery.py
```

Para gerar a galeria antes de compilar o firmware, crie a pasta build com `mkdir -p build`.
