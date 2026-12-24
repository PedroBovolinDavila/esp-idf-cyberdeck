# StarOS ✦ Cyberdeck

 
Para preparar um presente, edite main/profile.h. Escolha quatro saudações de até 14 caracteres, um nome com até sete e lembranças de até 20 caracteres por linha. Adapte também os seis bilhetes em main/ui/extras.c e o título do painel em main/panel.html. Mantenha as alterações pessoais em uma cópia privada.

Cyberdeck de bolso com um gato na abertura, um coelho no carrossel e um relógio de 24 horas. Escrito em C com ESP-IDF v5.4.4 para ESP32-S3. Funciona offline e oferece sincronização de hora e painel local via Wi-Fi.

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

### Wi-Fi e celular

1. Abra Configurações. Se já aparecer um IP local, use-o conforme o passo 4. Para cadastrar ou trocar a rede, pressione OK.
2. Conecte o celular à rede temporária **STAR-SETUP** usando os 12 dígitos do OLED. Mantenha essa conexão mesmo sem internet. Abra **http://192.168.4.1** e informe o mesmo código. O modo de configuração expira em três minutos e pode ser fechado com Voltar.
3. Digite o nome e a senha de uma rede doméstica de 2,4 GHz com WPA2, SSID com até 32 bytes e senha com 8 a 63 bytes. A placa substitui o cadastro anterior, tenta conectar automaticamente e repete a tentativa em caso de falha. Se o IP não aparecer, refaça o cadastro. 
4. Reconecte o celular à mesma rede doméstica. Abra http:// seguido do IP mostrado no visor. Use o novo código exibido abaixo do IP. O painel mostra a última carta, saldo, cuidados, desejos e sessões de foco. Atualiza a cada dez segundos.
5. Escreva uma cartinha de até 120 caracteres. Ela substitui a anterior e aparece em Cartinhas. Use as setas para mudar de página. A fonte do OLED converte os textos para maiúsculas sem acentos.

A página é local, servida pelo ESP em HTTP sem TLS. Use uma rede de confiança, sem encaminhar portas para a internet. O código é temporário e muda ao reiniciar ou trocar de modo. Credenciais, última carta, cartinha, saldo, decoração e histórico ficam na NVS da placa sem criptografia. Não publique dumps da flash. O firmware não inclui senhas.

Com acesso à internet, a hora é obtida via SNTP em pool.ntp.org e exibida em UTC−3. Sem sincronização, Relógio permite acertar horas e minutos com as setas e confirmar cada campo com OK. O ajuste manual se perde ao reiniciar.

### Outros aplicativos

| Aplicativo | Como usar |
| --- | --- |
| Céu Nosso | Personalize a lembrança em main/profile.h. A Lua é ilustrativa. As setas mostram o lugar e dois OK em até 650 ms revelam uma mensagem. |
| Motivos | Percorra seis bilhetes com as setas. |
| Casinha | Selecione alimentar, dar carinho, dormir, alternar entre coelho e abelha, decorar ou ver cuidados. OK realiza a ação. Três estrelas desbloqueiam três enfeites alternáveis gratuitamente. Os dois personagens compartilham os medidores. Abaixo de 15 aparece um alerta. Eles nunca morrem. Os medidores recomeçam ao reiniciar. |
| Jogos | Mova o cursor e acerte OK debaixo da estrela. Seis acertos em dez rodadas rendem duas estrelas. |
| Foco | Esquerda escolhe 5 minutos e direita 25 enquanto pausado. OK inicia ou pausa. Continua no menu e rende três estrelas ao concluir. |
| Diário | Escolha um humor e confirme com OK. Os sete registros mais recentes aparecem da esquerda para a direita. |
| Desejos | Pense em algo e pressione OK. A estrela cadente soma um pedido ao contador. |
| Conquistas | Use as setas. Revele uma carta, decore a casa, complete uma sessão, faça um pedido ou ganhe o jogo. |
| Soninho | Coloca os personagens para dormir. Qualquer botão sai da cena. Acorde pelo menu da Casinha. |

### Personalização e testes

Tudo que desenha no OLED fica em **main/ui**. Altere o cabeçalho em theme.c, as saudações em profile.h, os ícones em icons.c, a ilustração de cada carta em card_art.c e as animações em tarot.c. O framebuffer possui 1024 bytes. A fonte aceita até 21 caracteres por linha e usa ~ para Ã, @ para Õ e # para Ç.

**main/core** concentra regras, navegação, relógio, cuidados e o baralho. Altere os textos em cards.c. **main/drivers** contém os drivers e a conexão. O painel está em main/panel.html. A pinagem fica em main/board.h.

Na raiz do projeto, com GCC instalado, rode os testes. Apenas a galeria requer Python 3 e Pillow.

```bash
sh tests/run.sh
sh tests/gallery.sh
```

A galeria verifica que as 78 imagens são diferentes. Os testes cobrem a navegação, tiragens sem repetição, relógio, sessões de foco, decoração e a surpresa. O teste com celular exige uma placa e uma rede local.
