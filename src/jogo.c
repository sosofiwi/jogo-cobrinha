#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "jogo.h"

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

// Prepara o mapa, posiciona a cobra e sorteia comida/veneno
void inicializar_jogo(char mapa[LINHAS][COLUNAS], Cobrinha *cobra, Posicao *comida, Posicao *veneno, int *pontos) {
    int i, j;
    for(i = 0; i < LINHAS; i++)
        for(j = 0; j < COLUNAS; j++)
            mapa[i][j] = (i == 0 || i == LINHAS - 1 || j == 0 || j == COLUNAS - 1) ? '|' :'|';

    cobra->tamanho = 1;
    cobra->corpo[0].x = LINHAS / 2;
    cobra->corpo[0].y = COLUNAS / 2;
    cobra->direcao = 'D';

    *pontos = 0; // 1) zera a pontuação

    // 4) sorteia posições válidas pra comida e veneno
    *comida = gerar_posicao_livre(cobra, NULL, NULL);
    *veneno = gerar_posicao_livre(cobra, comida, NULL);
}

// Desenha o mapa, a cobra, a comida (🍎) e o veneno (💣) na tela
void desenhar_mapa(char mapa[LINHAS][COLUNAS], Cobrinha *cobra, Posicao *comida, Posicao *veneno, int pontos) {
    int i, j;
    for(i = 1; i < LINHAS - 1; i++)
        for(j = 1; j < COLUNAS - 1; j++)
            mapa[i][j] = ' ';

    mapa[comida->x][comida->y] = '*';
    mapa[veneno->x][veneno->y] = 'X';

    for(i = 0; i < cobra->tamanho; i++)
        mapa[cobra->corpo[i].x][cobra->corpo[i].y] = (i == 0) ? 'O' : 'o';

    printf("\033[H\033[J"); // limpa a tela (ANSI)
    printf("Pontuacao: %d\n\n", pontos);

    for(i = 0; i < LINHAS; i++) {
        for(j = 0; j < COLUNAS; j++) {
            if(mapa[i][j] == '*') printf("🍎");
            else if(mapa[i][j] == 'X') printf("💣");
            else printf("%c", mapa[i][j]);
        }
        printf("\n");
    }
}

// Calcula a próxima posição da cabeça, sem mover a cobra de verdade
Posicao calcular_proxima_cabeca(Cobrinha *cobra) {
    Posicao proxima = cobra->corpo[0];
    switch(toupper((unsigned char)cobra->direcao)) {
        case 'W': proxima.x--; break;
        case 'S': proxima.x++; break;
        case 'A': proxima.y--; break;
        case 'D': proxima.y++; break;
    }
    return proxima;
}

// 2) Move a cobra e cresce um segmento se "cresceu" for verdadeiro
void mover_cobra(Cobrinha *cobra, int cresceu) {
    int i;
    Posicao cauda_anterior = cobra->corpo[cobra->tamanho - 1];

    for(i = cobra->tamanho - 1; i > 0; i--)
        cobra->corpo[i] = cobra->corpo[i - 1];

    switch(toupper((unsigned char)cobra->direcao)) {
        case 'W': cobra->corpo[0].x--; break;
        case 'S': cobra->corpo[0].x++; break;
        case 'A': cobra->corpo[0].y--; break;
        case 'D': cobra->corpo[0].y++; break;
    }

    if(cresceu && cobra->tamanho < TAMANHO_MAX) {
        cobra->corpo[cobra->tamanho] = cauda_anterior;
        cobra->tamanho++;
    }
}

int verificar_colisao_parede(Cobrinha *cobra) {
    return (cobra->corpo[0].x <= 0 || cobra->corpo[0].x >= LINHAS - 1 ||
            cobra->corpo[0].y <= 0 || cobra->corpo[0].y >= COLUNAS - 1);
}

int verificar_colisao_corpo(Cobrinha *cobra) {
    int i;
    for(i = 1; i < cobra->tamanho; i++)
        if(cobra->corpo[0].x == cobra->corpo[i].x && cobra->corpo[0].y == cobra->corpo[i].y)
            return 1;
    return 0;
}

// 3) Captura uma tecla (WASD ou seta) sem precisar apertar Enter
char capturar_tecla(void) {
    char tecla = 0;
#ifdef _WIN32
    int codigo = _getch();
    if(codigo == 224 || codigo == 0) {
        switch(_getch()) {
            case 72: tecla = 'W'; break;
            case 80: tecla = 'S'; break;
            case 75: tecla = 'A'; break;
            case 77: tecla = 'D'; break;
        }
    } else {
        tecla = (char)codigo;
    }
#else
    struct termios original, novo;
    tcgetattr(STDIN_FILENO, &original);
    novo = original;
    novo.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &novo);

    int c = getchar();
    if(c == 27) {
        int c2 = getchar(), c3 = getchar();
        if(c2 == '[') {
            switch(c3) {
                case 'A': tecla = 'W'; break;
                case 'B': tecla = 'S'; break;
                case 'D': tecla = 'A'; break;
                case 'C': tecla = 'D'; break;
            }
        }
    } else {
        tecla = (char)c;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
#endif
    return tecla;
}

// 3) Valida a tecla e evita inverter 180 graus sobre o próprio corpo
void definir_direcao(Cobrinha *cobra, char tecla) {
    char nova = (char)toupper((unsigned char)tecla);
    if(nova != 'W' && nova != 'A' && nova != 'S' && nova != 'D') return;

    if(cobra->tamanho > 1 &&
       ((cobra->direcao == 'W' && nova == 'S') || (cobra->direcao == 'S' && nova == 'W') ||
        (cobra->direcao == 'A' && nova == 'D') || (cobra->direcao == 'D' && nova == 'A')))
        return;

    cobra->direcao = nova;
}

// 4) Comida, veneno e sorteio de posição livre
int verificar_comeu_comida(Posicao proxima_cabeca, Posicao *comida) {
    return (proxima_cabeca.x == comida->x && proxima_cabeca.y == comida->y);
}

int verificar_comeu_veneno(Posicao proxima_cabeca, Posicao *veneno) {
    return (proxima_cabeca.x == veneno->x && proxima_cabeca.y == veneno->y);
}

Posicao gerar_posicao_livre(Cobrinha *cobra, Posicao *evitar1, Posicao *evitar2) {
    Posicao pos;
    int livre, i;
    do {
        livre = 1;
        pos.x = 1 + rand() % (LINHAS - 2);
        pos.y = 1 + rand() % (COLUNAS - 2);

        for(i = 0; i < cobra->tamanho; i++)
            if(cobra->corpo[i].x == pos.x && cobra->corpo[i].y == pos.y) { livre = 0; break; }

        if(livre && evitar1 && evitar1->x == pos.x && evitar1->y == pos.y) livre = 0;
        if(livre && evitar2 && evitar2->x == pos.x && evitar2->y == pos.y) livre = 0;
    } while(!livre);
    return pos;
}
