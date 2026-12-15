# Semáforo musical com Arduino Uno R3

Projeto de semáforo feito com Arduino Uno R3, display de 7 segmentos, botão, LEDs auxiliares e buzzer passivo. O firmware é gerenciado com PlatformIO no VS Code.

## Recursos

- Alterna as luzes verde, amarela e vermelha e percorre os números de 1 a 9 no display.
- Usa o botão para ligar e desligar a sequência.
- Aciona cinco LEDs auxiliares em sequência.
- Toca uma faixa por vez sem bloquear a atualização do semáforo.
- Embaralha a playlist e evita repetir uma faixa até todas terem tocado.
- Antes de cada faixa seguinte, mostra 3, 2, 1 no display e dá um bipe em cada número.

As faixas atualmente codificadas são Mario, Song of Storms, Zelda's Lullaby, Epona's Song, Song of Time, Saria's Song e uma versão reduzida de Gerudo Valley. Algumas melodias são trechos curtos com motivos repetidos.

## Demonstração

Clique na imagem para abrir o vídeo da demonstração:

[![Prévia do projeto no VS Code](docs/media/codigo-no-vscode.jpeg)](docs/media/demonstracao.mp4)

O vídeo e a imagem também estão disponíveis em [`docs/media`](docs/media/).

## Componentes

- Arduino Uno R3
- Display de 7 segmentos 5161AS de cátodo comum (confirme o pinout do seu componente)
- 3 LEDs do semáforo e 5 LEDs auxiliares
- Resistores de 220–330 Ω para cada LED e para cada segmento do display
- Botão de pressão
- Buzzer passivo (necessário para reproduzir as notas das músicas)
- Protoboard e jumpers

## Ligações

| Componente | Pino do Arduino |
| --- | --- |
| LED verde | D9 |
| LED amarelo | D10 |
| LED vermelho | D8 |
| Buzzer passivo | D11 |
| Botão | D12 e GND |
| LEDs auxiliares | D13, D4, D5, D6 e D7 |
| Segmentos A, B, C, D, E, F, G | A0, A1, A2, A3, A4, A5 e D2 |

O botão usa `INPUT_PULLUP`, portanto deve fechar o circuito entre D12 e GND quando pressionado. Coloque um resistor em série com cada LED e cada segmento. Ligue o cátodo comum do display ao GND. Verifique o pinout do display antes de energizar a montagem.

Use um buzzer **passivo** no pino D11: o código usa `tone()` para gerar as diferentes frequências das melodias. Um buzzer ativo não reproduz corretamente essas notas.

## Abrir, compilar e gravar

1. Instale a extensão **PlatformIO IDE** no VS Code.
2. Abra esta pasta no VS Code.
3. Conecte o Uno R3 por USB.
4. No painel PlatformIO, selecione **uno → General → Build**.
5. Se a compilação terminar com `SUCCESS`, selecione **uno → General → Upload**.

O PlatformIO usa a placa `uno` e detecta a porta serial automaticamente. Se necessário, configure `upload_port` em `platformio.ini` com a porta do seu computador.

## Arquivos

- `src/main.cpp`: controle do semáforo, do display, do botão, da playlist e do buzzer.
- `src/notes.h`: frequências das notas musicais.
- `platformio.ini`: configuração do ambiente PlatformIO para o Arduino Uno.

As notas e os tempos de algumas faixas são arranjos simplificados para buzzer piezo; não são gravações ou reprodução de áudio original. A contagem do semáforo continua durante a música e durante as transições entre faixas.
