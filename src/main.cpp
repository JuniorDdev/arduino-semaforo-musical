#include <Arduino.h>
#include "notes.h"

// Pinos
const uint8_t LED_VERDE = 9;
const uint8_t LED_AMARELO = 10;
const uint8_t LED_VERMELHO = 8;
const uint8_t BUZZER = 11; // buzzer passivo
const uint8_t BOTAO = 12;

const uint8_t ledsExtras[] = {13, 4, 5, 6, 7};
const uint8_t quantidadeLedsExtras = sizeof(ledsExtras) / sizeof(ledsExtras[0]);

// Segmentos do display na ordem A, B, C, D, E, F, G
const uint8_t segmentos[] = {A0, A1, A2, A3, A4, A5, 2};

// Padrões dos números de 1 a 9 para display de cátodo comum
const uint8_t numeros[9][7] = {
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

// ============================================================================
// MELODIAS
// ============================================================================

// 1. Mário (Original)
const uint16_t notasMario[] = {
  NOTE_E5, NOTE_E5, 0, NOTE_E5, 0, NOTE_C5, NOTE_E5, 0,
  NOTE_G5, 0, 0, 0, NOTE_G4, 0, 0, 0,
  NOTE_C5, 0, 0, NOTE_G4, 0, 0, NOTE_E4, 0,
  0, NOTE_A4, 0, NOTE_B4, 0, NOTE_AS4, NOTE_A4, 0,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, 0, NOTE_F5, NOTE_G5, 0,
  NOTE_E5, 0, NOTE_C5, NOTE_D5, NOTE_B4, 0, 0, 0,
  NOTE_C5, 0, 0, NOTE_G4, 0, 0, NOTE_E4, 0,
  0, NOTE_A4, 0, NOTE_B4, 0, NOTE_AS4, NOTE_A4, 0,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, 0, NOTE_F5, NOTE_G5, 0,
  NOTE_E5, 0, NOTE_C5, NOTE_D5, NOTE_B4, 0, 0, 0
};
const int8_t duracoesMario[] = {
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8
};

// 2. Song of Storms (Zelda)
const uint16_t notasSongOfStorms[] = {
  NOTE_D4, NOTE_A4, NOTE_A4, 0, NOTE_E4, NOTE_B4,
  NOTE_F4, NOTE_C5, NOTE_C5, 0, NOTE_E4, NOTE_B4,
  NOTE_D4, NOTE_A4, NOTE_A4, 0, NOTE_E4, NOTE_B4,
  NOTE_F4, NOTE_C5, NOTE_C5, 0, NOTE_E4, NOTE_B4,
  NOTE_D4, NOTE_F4, NOTE_D5,
  NOTE_D4, NOTE_F4, NOTE_D5,
  NOTE_E5, NOTE_F5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_C5, NOTE_A4,
  NOTE_A4, NOTE_D4, NOTE_F4, NOTE_G4,
  NOTE_A4,
  NOTE_A4, NOTE_D4, NOTE_F4, NOTE_G4,
  NOTE_E4,
  NOTE_D4, NOTE_F4, NOTE_D5,
  NOTE_D4, NOTE_F4, NOTE_D5,
  NOTE_E5, NOTE_F5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_C5, NOTE_A4,
  NOTE_A4, NOTE_D4, NOTE_F4, NOTE_G4,
  NOTE_A4, NOTE_A4,
  NOTE_D4
};
const int8_t duracoesSongOfStorms[] = {
  4, 4, 4, 8, 8, 2,
  4, 4, 4, 8, 8, 2,
  4, 4, 4, 8, 8, 2,
  4, 4, 4, 8, 8, 2,
  8, 8, 2,
  8, 8, 2,
  -4, 8, 8, 8,
  8, 8, 2,
  4, 4, 8, 8,
  -2,
  4, 4, 8, 8,
  -2,
  8, 8, 2,
  8, 8, 2,
  -4, 8, 8, 8,
  8, 8, 2,
  4, 4, 8, 8,
  2, 4,
  1
};

// 3. Zelda's Lullaby
const uint16_t notasZeldasLullaby[] = {
  NOTE_B4, NOTE_D5, NOTE_A4, NOTE_B4, NOTE_D5, NOTE_A4,
  NOTE_B4, NOTE_D5, NOTE_A4, NOTE_B4, NOTE_D5, NOTE_A4
};
const int8_t duracoesZeldasLullaby[] = {
  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
};

// 4. Epona's Song
const uint16_t notasEponasSong[] = {
  NOTE_D5, NOTE_B4, NOTE_A4, NOTE_D5, NOTE_B4, NOTE_A4,
  NOTE_D5, NOTE_B4, NOTE_A4, NOTE_D5, NOTE_B4, NOTE_A4
};
const int8_t duracoesEponasSong[] = {
  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
};

// 5. Song of Time
const uint16_t notasSongOfTime[] = {
  NOTE_A4, NOTE_D4, NOTE_F4, NOTE_A4, NOTE_D4, NOTE_F4,
  NOTE_A4, NOTE_D4, NOTE_F4, NOTE_A4, NOTE_D4, NOTE_F4
};
const int8_t duracoesSongOfTime[] = {
  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4
};

// 6. Saria's Song (Lost Woods)
const uint16_t notasSariasSong[] = {
  NOTE_F4, NOTE_A4, NOTE_B4, NOTE_F4, NOTE_A4, NOTE_B4,
  NOTE_F4, NOTE_A4, NOTE_B4, NOTE_F4, NOTE_A4, NOTE_B4
};
const int8_t duracoesSariasSong[] = {
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8
};

// 7. Gerudo Valley (Refrão reduzido)
const uint16_t notasGerudoValley[] = {
  NOTE_E4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_E4, NOTE_A4, NOTE_B4, NOTE_C5,
  NOTE_F4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_F4, NOTE_A4, NOTE_B4, NOTE_C5,
  NOTE_D4, NOTE_G4, NOTE_A4, NOTE_B4, NOTE_D4, NOTE_G4, NOTE_A4, NOTE_B4
};
const int8_t duracoesGerudoValley[] = {
  4, 4, 4, 4, 4, 4, 4, 4,
  4, 4, 4, 4, 4, 4, 4, 4,
  4, 4, 4, 4, 4, 4, 4, 4
};

// ============================================================================
// GERENCIADOR DE MÚSICA (GENÉRICO E NÃO-BLOQUEANTE)
// ============================================================================

const uint16_t TEMPO_MARIO = 200; // BPM padrão
const uint8_t TOTAL_NOTAS_MARIO = sizeof(notasMario) / sizeof(notasMario[0]);

bool musicaTocando = false;
uint16_t indiceNotaAtual = 0;
uint16_t totalNotasAtual = 0;
unsigned long tempoInicioNota = 0;
unsigned long duracaoNotaAtual = 0;

// Ponteiros para a música que está tocando agora
const uint16_t* melodiaAtual = notasMario;
const int8_t* ritmoAtual = duracoesMario;
uint16_t tempoAtual = TEMPO_MARIO;

// Playlist embaralhada: cada faixa toca uma vez antes de embaralhar novamente.
enum IdFaixa : uint8_t {
  FAIXA_MARIO,
  FAIXA_STORMS,
  FAIXA_LULLABY,
  FAIXA_EPONA,
  FAIXA_TIME,
  FAIXA_SARIA,
  FAIXA_GERUDO,
  TOTAL_FAIXAS
};
uint8_t playlist[TOTAL_FAIXAS];
uint8_t posicaoPlaylist = 0;
uint8_t ultimaFaixa = 255;

// Contagem 3-2-1 antes de começar cada faixa seguinte.
bool contagemTrocaFaixa = false;
uint8_t numeroContagem = 0;
unsigned long tempoProximaContagem = 0;
const unsigned long INTERVALO_CONTAGEM = 1000;

// ============================================================================
// ESTADO DO SEMÁFORO
// ============================================================================
bool semaforoLigado = false;
bool botaoAnterior = HIGH;
uint8_t etapa = 0;
uint8_t ledExtraAtual = 0;
unsigned long tempoAnterior = 0;
const unsigned long DURACAO_ETAPA = 1100;

// ============================================================================
// ESTADO DO BIPE
// ============================================================================
bool bipeAtivo = false;
unsigned long tempoInicioBipe = 0;
const unsigned long DURACAO_BIPE = 100;
const uint16_t NOTA_BIPE = NOTE_C5;

// ============================================================================
// FUNÇÕES DE APOIO
// ============================================================================
void desligarTudo() {
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_VERMELHO, LOW);
  for (uint8_t i = 0; i < quantidadeLedsExtras; i++) {
    digitalWrite(ledsExtras[i], LOW);
  }
}

void apagarDisplay() {
  for (uint8_t i = 0; i < 7; i++) {
    digitalWrite(segmentos[i], LOW);
  }
}

void mostrarNumero(uint8_t numero) {
  if (numero < 1 || numero > 9) {
    apagarDisplay();
    return;
  }
  for (uint8_t i = 0; i < 7; i++) {
    digitalWrite(segmentos[i], numeros[numero - 1][i]);
  }
}

void acenderLedExtra() {
  for (uint8_t i = 0; i < quantidadeLedsExtras; i++) {
    digitalWrite(ledsExtras[i], LOW);
  }
  digitalWrite(ledsExtras[ledExtraAtual], HIGH);
}

void iniciarBipe() {
  if (musicaTocando) return; // Bipe não interrompe música
  tone(BUZZER, NOTA_BIPE, DURACAO_BIPE);
  bipeAtivo = true;
  tempoInicioBipe = millis();
}

void atualizarBipe() {
  if (bipeAtivo && millis() - tempoInicioBipe >= DURACAO_BIPE) {
    noTone(BUZZER);
    bipeAtivo = false;
  }
}

// ============================================================================
// MOTOR DE MÚSICA (NÃO-BLOQUEANTE)
// ============================================================================
unsigned long calcularDuracaoNota(int8_t divisor) {
  const unsigned long semibreve = (60000UL * 4UL) / tempoAtual;
  if (divisor > 0) {
    return semibreve / divisor;
  }

  const uint8_t divisorAbsoluto = (uint8_t)(-divisor);
  return ((semibreve / divisorAbsoluto) * 3UL) / 2UL; // pontuada: +50%
}

void iniciarNotaAtual() {
  const int8_t divisor = ritmoAtual[indiceNotaAtual];
  duracaoNotaAtual = calcularDuracaoNota(divisor);
  tempoInicioNota = millis();

  if (melodiaAtual[indiceNotaAtual] == 0) {
    noTone(BUZZER);
  } else {
    // Toca 90% da duração; os 10% restantes formam o intervalo entre notas.
    tone(BUZZER, melodiaAtual[indiceNotaAtual], (duracaoNotaAtual * 9UL) / 10UL);
  }
}

void tocarMelodia(const uint16_t* melodia, const int8_t* ritmo, uint16_t totalNotas, uint16_t tempo = TEMPO_MARIO) {
  melodiaAtual = melodia;
  ritmoAtual = ritmo;
  totalNotasAtual = totalNotas;
  tempoAtual = tempo;

  musicaTocando = true;
  bipeAtivo = false;
  indiceNotaAtual = 0;
  iniciarNotaAtual();
}

void atualizarMusica() {
  if (!musicaTocando) return;

  const unsigned long agora = millis();
  const unsigned long decorrido = agora - tempoInicioNota;
  if (decorrido < duracaoNotaAtual) return;

  indiceNotaAtual++;
  if (indiceNotaAtual >= totalNotasAtual) {
    musicaTocando = false;
    noTone(BUZZER);
    return;
  }

  iniciarNotaAtual();
}

void embaralharPlaylist() {
  for (uint8_t i = 0; i < TOTAL_FAIXAS; i++) playlist[i] = i;

  for (int8_t i = TOTAL_FAIXAS - 1; i > 0; i--) {
    const uint8_t j = random((uint8_t)i + 1);
    const uint8_t temporaria = playlist[i];
    playlist[i] = playlist[j];
    playlist[j] = temporaria;
  }

  // Evita repetir a última faixa na virada de um ciclo para o próximo.
  if (ultimaFaixa != 255 && playlist[0] == ultimaFaixa) {
    const uint8_t temporaria = playlist[0];
    playlist[0] = playlist[1];
    playlist[1] = temporaria;
  }
  posicaoPlaylist = 0;
}

void iniciarFaixa(uint8_t id) {
  bipeAtivo = false;
  noTone(BUZZER);

  switch (id) {
    case FAIXA_MARIO:
      tocarMelodia(notasMario, duracoesMario, TOTAL_NOTAS_MARIO);
      break;
    case FAIXA_STORMS:
      tocarMelodia(notasSongOfStorms, duracoesSongOfStorms,
                   sizeof(notasSongOfStorms) / sizeof(notasSongOfStorms[0]), 108);
      break;
    case FAIXA_LULLABY:
      tocarMelodia(notasZeldasLullaby, duracoesZeldasLullaby,
                   sizeof(notasZeldasLullaby) / sizeof(notasZeldasLullaby[0]));
      break;
    case FAIXA_EPONA:
      tocarMelodia(notasEponasSong, duracoesEponasSong,
                   sizeof(notasEponasSong) / sizeof(notasEponasSong[0]));
      break;
    case FAIXA_TIME:
      tocarMelodia(notasSongOfTime, duracoesSongOfTime,
                   sizeof(notasSongOfTime) / sizeof(notasSongOfTime[0]));
      break;
    case FAIXA_SARIA:
      tocarMelodia(notasSariasSong, duracoesSariasSong,
                   sizeof(notasSariasSong) / sizeof(notasSariasSong[0]));
      break;
    case FAIXA_GERUDO:
      tocarMelodia(notasGerudoValley, duracoesGerudoValley,
                   sizeof(notasGerudoValley) / sizeof(notasGerudoValley[0]));
      break;
  }

  ultimaFaixa = id;
}

void iniciarProximaFaixa() {
  if (posicaoPlaylist >= TOTAL_FAIXAS) embaralharPlaylist();
  iniciarFaixa(playlist[posicaoPlaylist++]);
}

void iniciarContagemTroca() {
  contagemTrocaFaixa = true;
  numeroContagem = 3;
  mostrarNumero(numeroContagem);
  iniciarBipe();
  tempoProximaContagem = millis() + INTERVALO_CONTAGEM;
}

void atualizarTrocaFaixa() {
  if (!semaforoLigado || musicaTocando) return;

  if (!contagemTrocaFaixa) {
    iniciarContagemTroca();
    return;
  }

  if (millis() < tempoProximaContagem) return;

  if (numeroContagem > 1) {
    numeroContagem--;
    mostrarNumero(numeroContagem);
    iniciarBipe();
    tempoProximaContagem = millis() + INTERVALO_CONTAGEM;
    return;
  }

  contagemTrocaFaixa = false;
  mostrarNumero(etapa + 1); // volta ao número atual do semáforo
  iniciarProximaFaixa();
}

// ============================================================================
// LÓGICA DO SEMÁFORO E MÚSICAS DE ZELDA
// ============================================================================
void mostrarEtapa() {
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_VERMELHO, LOW);

  if (etapa % 3 == 0) {
    digitalWrite(LED_VERDE, HIGH);
  } else if (etapa % 3 == 1) {
    digitalWrite(LED_AMARELO, HIGH);
  } else {
    digitalWrite(LED_VERMELHO, HIGH);
  }

  if (!contagemTrocaFaixa) {
    mostrarNumero(etapa + 1);
  }
  acenderLedExtra();
}

void iniciarSemaforo() {
  semaforoLigado = true;
  etapa = 0;
  ledExtraAtual = 0;
  contagemTrocaFaixa = false;
  ultimaFaixa = 255;
  randomSeed(micros());
  embaralharPlaylist();
  iniciarProximaFaixa();

  // Configura a primeira etapa
  digitalWrite(LED_VERDE, HIGH);
  mostrarNumero(1);
  acenderLedExtra();
  tempoAnterior = millis();
}

void pararSemaforo() {
  semaforoLigado = false;
  musicaTocando = false;
  contagemTrocaFaixa = false;
  bipeAtivo = false;
  desligarTudo();
  apagarDisplay();
  noTone(BUZZER);
}

// ============================================================================
// SETUP E LOOP
// ============================================================================
void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(BOTAO, INPUT_PULLUP);

  for (uint8_t i = 0; i < quantidadeLedsExtras; i++) {
    pinMode(ledsExtras[i], OUTPUT);
  }
  for (uint8_t i = 0; i < 7; i++) {
    pinMode(segmentos[i], OUTPUT);
  }

  desligarTudo();
  apagarDisplay();
  noTone(BUZZER);
}

void loop() {
  atualizarMusica();
  atualizarBipe();
  atualizarTrocaFaixa();

  const bool botaoAtual = digitalRead(BOTAO);
  if (botaoAnterior == HIGH && botaoAtual == LOW) {
    delay(50); // debounce
    if (digitalRead(BOTAO) == LOW) {
      if (semaforoLigado) {
        pararSemaforo();
      } else {
        iniciarSemaforo();
      }
    }
  }
  botaoAnterior = botaoAtual;

  if (semaforoLigado && millis() - tempoAnterior >= DURACAO_ETAPA) {
    tempoAnterior = millis();
    etapa = (etapa + 1) % 9;
    ledExtraAtual = (ledExtraAtual + 1) % quantidadeLedsExtras;
    mostrarEtapa();
  }
}
