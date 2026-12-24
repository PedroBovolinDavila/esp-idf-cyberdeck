# StarOS ✦ Cyberdeck

 
Para preparar um presente, edite main/profile.h. Escolha quatro saudações de até 14 caracteres, um nome com até sete e lembranças de até 20 caracteres por linha. Adapte também os seis bilhetes em main/ui/extras.c e o título do painel em main/panel.html. Mantenha as alterações pessoais em uma cópia privada.

Cyberdeck de bolso com um gato na abertura, um quarto isométrico e um relógio de 24 horas. Escrito em C com ESP-IDF v5.4.4 para ESP32-S3. Funciona offline e oferece sincronização de hora e painel local via Wi-Fi.

![Abertura, saudação, treze ícones, relógio, Tarot e Casinha](docs/telas.png)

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

## Primeiros passos

Aguarde quatro segundos ou toque para pular a abertura. Solte e pressione qualquer botão para entrar. Use esquerda e direita para percorrer o carrossel, OK para abrir e Voltar para fechar. Na saudação aparece um apelido escolhido entre quatro.

### Tarot

![Tiragem animada do firmware](docs/tarot.gif)

- Selecione uma carta, três cartas ou Álbum. Confirme com OK. Outro OK pula o embaralhamento.
- Mova o coração e confirme a carta. OK mostra a reflexão e outro OK continua. Na tiragem tripla, as posições representam ontem, hoje e amanhã. Use as setas para rever as cartas já reveladas.
- O álbum permite percorrer o baralho e alternar ilustração e texto com OK. Voltar fecha o texto ou retorna à escolha de tiragem.
- São 22 arcanos maiores com símbolos próprios e 56 menores no estilo de cartas de naipe. As figuras combinam emblemas de corte com os quatro naipes. As reflexões são autorais, para entretenimento. Cada revelação rende uma estrela, até 999. O álbum não dá pontos.

![As 78 cartas na ordem do álbum](docs/cartas.png)

### Casinha

![Animação da Casinha capturada do framebuffer](docs/casinha.gif)

O coelho e a cachorrinha com estrela circulam pelo tapete, brincam com a bola e descansam juntos. A janela acompanha o relógio. Em Casinha, escolha uma interação com as setas e confirme com OK. Há comida, carinho, sono, brincadeira, decoração e medidores compartilhados. Três estrelas desbloqueiam os enfeites. Os cuidados recomeçam ao ligar e os personagens nunca morrem.

A lógica das poses está em main/core/room.c. Para redesenhar o quarto ou trocar os sprites, edite main/ui/room_art.c. A cena fixa usa um cache de 1 KiB e quadros idênticos não são reenviados pelo barramento I²C.

### Wi-Fi e celular

1. Abra Configurações. Se já houver IP, pule para o passo 4. Para configurar ou trocar o Wi-Fi, pressione OK na tela principal de Configurações.
2. Conecte o celular à rede **STAR-SETUP** com os 12 dígitos do visor. Mantenha a conexão mesmo sem internet. Abra http://192.168.4.1 e use o primeiro perfil com esse código. O modo temporário dura três minutos.
3. Cadastre o Wi-Fi doméstico de 2,4 GHz com WPA2, nome de até 32 bytes e senha de 8 a 63 bytes. Volte à rede doméstica. Com internet o relógio sincroniza por SNTP em UTC−3. Sem sincronização, ajuste no aplicativo Relógio.
4. Na mesma rede da placa, abra http:// seguido do IP do visor. O IP pode mudar depois de um reinício.
5. **Primeiro acesso de Remetente** — Antes de entregar a placa, pressione uma seta em Configurações. Anote os 12 dígitos em local seguro antes de entrar no perfil Remetente. Esse PIN é persistente e desaparece do visor após o primeiro login. Não há recuperação pelo painel. Até esse primeiro login, quem tiver acesso físico pode consultá-lo.
6. **Destinatário** — Use o código da tela principal de Configurações. Esse código muda quando a placa reinicia ou troca de modo Wi-Fi. Os dois perfis podem acompanhar a Casinha e a última carta.

### Desejos e cartinhas

- Destinatário abre Desejos no aparelho e aperta OK. Se o painel dela estiver aberto em primeiro plano, em cerca de dois segundos aparece o formulário. Se estiver fechado, o pedido aguarda a próxima visita. O ESP não consegue iniciar o navegador ou desbloquear o celular.
- A mensagem aceita até 240 bytes UTF-8. Acentos e emojis podem ocupar vários bytes. O contador muda quando a placa salva o texto. Uma mesma solicitação não aceita dois envios.
- Remetente recebe os seis desejos mais recentes, em ordem do mais novo para o mais antigo. A caixa atualiza a cada dois segundos enquanto o painel está visível. Remetente também pode enviar uma cartinha de até 120 caracteres para o OLED. A nova cartinha substitui a anterior.
- O acesso funciona apenas na rede local, em HTTP sem criptografia. Use Wi-Fi de confiança e não abra portas no roteador. As credenciais, pedidos, código persistente e dados dos aplicativos ficam na NVS sem criptografia. Evite informações sensíveis. Não há notificações externas.

### Outros aplicativos

| Aplicativo | Como usar |
| --- | --- |
| Céu Nosso | Personalize a lembrança em main/profile.h. A Lua é ilustrativa. As setas mostram o lugar e dois OK em até 650 ms revelam uma mensagem. |
| Motivos | Percorra seis bilhetes com as setas. |
| Casinha | Selecione alimentar, dar carinho, dormir, brincar com a bola, decorar ou ver cuidados. OK realiza a ação. Três estrelas desbloqueiam três enfeites alternáveis gratuitamente. Os dois personagens compartilham os medidores. Abaixo de 15 aparece um alerta. Eles nunca morrem. Os medidores recomeçam ao reiniciar. |
| Jogos | Mova o cursor e acerte OK debaixo da estrela. Seis acertos em dez rodadas rendem duas estrelas. |
| Foco | Esquerda escolhe 5 minutos e direita 25 enquanto pausado. OK inicia ou pausa. Continua no menu e rende três estrelas ao concluir. |
| Diário | Escolha um humor e confirme com OK. Os sete registros mais recentes aparecem da esquerda para a direita. |
| Desejos | Pressione OK para escrever no painel do celular. |
| Conquistas | Use as setas. Revele uma carta, decore a casa, complete uma sessão, faça um pedido ou ganhe o jogo. |
| Soninho | Coloca os personagens para dormir. Qualquer botão sai da cena. Acorde pelo menu da Casinha. |

### Personalização e testes

Tudo que desenha no OLED fica em **main/ui**. Altere o cabeçalho em theme.c, as saudações em profile.h, os ícones em icons.c, a ilustração de cada carta em card_art.c e as animações em tarot.c. O framebuffer possui 1024 bytes. A fonte aceita até 21 caracteres por linha e usa ~ para Ã, @ para Õ e # para Ç.

**main/core** concentra regras, navegação, relógio, cuidados e o baralho. Altere os textos em cards.c. **main/drivers** contém os drivers e a conexão. O painel está em main/panel.html. A pinagem fica em main/board.h.

Na raiz do projeto, com GCC instalado, rode os testes. Apenas a galeria requer Python 3 e Pillow.

```bash
sh tests/run.sh
sh tests/mailbox.sh  # requer cJSON do ESP-IDF
node tests/panel.js  # Node 18+
sh tests/gallery.sh
```

A galeria verifica que as 78 imagens são diferentes. Os testes cobrem a navegação, tiragens sem repetição, relógio, sessões de foco, decoração e a surpresa. O teste com celular exige uma placa e uma rede local.
