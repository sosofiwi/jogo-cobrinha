// jogo.h
#ifndef JOGO_H
#define JOGO_H

#define LINHAS 15
#define COLUNAS 30
#define TAMANHO_MAX 100
#define PONTOS_POR_COMIDA 10

// Struct para armazenar coordenadas X e Y
typedef struct {
    int x;
    int y;
} Posicao;

// Struct para a Cobrinha
typedef struct {
    Posicao corpo[TAMANHO_MAX]; // Vetor para o corpo da cobra
    int tamanho;
    char direcao;       // 'W', 'A', 'S', 'D'
} Cobrinha;

// ---- Funções originais ----
void inicializar_jogo(char mapa[LINHAS][COLUNAS], Cobrinha *cobra, Posicao *comida, Posicao *veneno, int *pontos);
void desenhar_mapa(char mapa[LINHAS][COLUNAS], Cobrinha *cobra, Posicao *comida, Posicao *veneno, int pontos);

// ---- 1) Sistema de pontos ----
// (pontos são somados/impressos diretamente no main.c e exibidos em desenhar_mapa)

// ---- 2) Crescimento da cobra ----
Posicao calcular_proxima_cabeca(Cobrinha *cobra);
void mover_cobra(Cobrinha *cobra, int cresceu);
int verificar_colisao_parede(Cobrinha *cobra);
int verificar_colisao_corpo(Cobrinha *cobra);

// ---- 3) Controle via WASD ou setas do teclado ----
char capturar_tecla(void);
void definir_direcao(Cobrinha *cobra, char tecla);

// ---- 4) Spawn de comida e veneno em posições aleatórias ----
int verificar_comeu_comida(Posicao proxima_cabeca, Posicao *comida);
int verificar_comeu_veneno(Posicao proxima_cabeca, Posicao *veneno);
Posicao gerar_posicao_livre(Cobrinha *cobra, Posicao *evitar1, Posicao *evitar2);

#endif
