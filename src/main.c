#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jogo.h"

int main() {
    char mapa[LINHAS][COLUNAS];
    Cobrinha cobra;
    Posicao comida;
    Posicao veneno;
    int pontos;
    int fim_de_jogo = 0;
    char tecla;

    // Semente para os números aleatórios (posições de comida/veneno)
    srand((unsigned int)time(NULL));

    // Chamada da função modular para preparar o jogo
    inicializar_jogo(mapa, &cobra, &comida, &veneno, &pontos);

    printf("--- JOGO DA COBRINHA ---\n");
    printf("Use W A S D ou as SETAS do teclado para se mover.\n");
    printf("Comida (*) da pontos e faz a cobra crescer. Veneno (X) MATA a cobra!\n");
    printf("Pressione Q para sair.\n\n");
    printf("Pressione ENTER para comecar...");
    getchar();

    // Loop principal do jogo
    do {
        desenhar_mapa(mapa, &cobra, &comida, &veneno, pontos);

        printf("\nCabeca da cobra em: (%d, %d) | Tamanho: %d\n",
               cobra.corpo[0].x, cobra.corpo[0].y, cobra.tamanho);

        // 3) Captura tecla (WASD ou seta) sem precisar de Enter
        tecla = capturar_tecla();

        if(tecla == 'Q' || tecla == 'q') {
            break;
        }

        definir_direcao(&cobra, tecla);

        // 4) Verifica ANTES de mover se a cobra vai comer comida/veneno
        Posicao proxima_cabeca = calcular_proxima_cabeca(&cobra);
        int vai_comer_comida = verificar_comeu_comida(proxima_cabeca, &comida);
        int vai_comer_veneno = verificar_comeu_veneno(proxima_cabeca, &veneno);

        // 2) Move a cobra (cresce automaticamente se vai_comer_comida for verdadeiro)
        mover_cobra(&cobra, vai_comer_comida);

        // Verifica se o jogo deve terminar
        if(verificar_colisao_parede(&cobra) || verificar_colisao_corpo(&cobra) || vai_comer_veneno) {
            desenhar_mapa(mapa, &cobra, &comida, &veneno, pontos);
            printf("\n\xF0\x9F\x92\xA5 GAME OVER!\n");

            if(vai_comer_veneno) {
                printf("Voce comeu o veneno e morreu!\n");
            } else if(verificar_colisao_corpo(&cobra)) {
                printf("Voce colidiu com o proprio corpo!\n");
            } else {
                printf("Voce colidiu com a parede!\n");
            }

            fim_de_jogo = 1;
        }
        // 1) Soma e mostra os pontos ganhos ao comer a comida
        else if(vai_comer_comida) {
            pontos += PONTOS_POR_COMIDA;
            printf("\n+%d pontos! Pontuacao total: %d\n", PONTOS_POR_COMIDA, pontos);

            // 4) Sorteia uma nova comida em posição livre, evitando o veneno
            comida = gerar_posicao_livre(&cobra, &veneno, NULL);
        }

    } while(!fim_de_jogo);

    printf("\nPontuacao final: %d\n", pontos);
    printf("Obrigado por jogar!\n");
    return 0;
}
