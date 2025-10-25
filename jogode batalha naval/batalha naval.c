#include <stdio.h>

int main() {
    int tabuleiro[10][10];
    int i, j;
    int navioHorizontal[3] = {3, 3, 3};
    int navioVertical[3] = {3, 3, 3};
    int navioDiagonal1[3] = {3, 3, 3};
    int navioDiagonal2[3] = {3, 3, 3};
    int sobreposicao = 0;

    // Coordenadas dos navios
    int linhaH = 2, colunaH = 3;
    int linhaV = 5, colunaV = 6;
    int linhaD1 = 5, colunaD1 = 1;
    int linhaD2 = 3, colunaD2 = 7;

    // === MATRIZES DE HABILIDADE 
    int cone[5][5] = {
        {0, 0, 1, 0, 0},
        {0, 1, 1, 1, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    int cruz[5][5] = {
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0}
    };

    int octaedro[5][5] = {
        {0, 0, 1, 0, 0},
        {0, 1, 1, 1, 0},
        {1, 1, 1, 1, 1},
        {0, 1, 1, 1, 0},
        {0, 0, 1, 0, 0}
    };

    // Coordenadas de origem das habilidades no tabuleiro
    int origemConeL = 2, origemConeC = 2;
    int origemCruzL = 5, origemCruzC = 5;
    int origemOctL  = 7, origemOctC  = 3;

    // Inicializa o tabuleiro com água (0)
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            tabuleiro[i][j] = 0;
        }
    }

    // Posiciona o navio horizontal
    if (colunaH + 3 <= 10) {
        for (j = 0; j < 3; j++) {
            tabuleiro[linhaH][colunaH + j] = navioHorizontal[j];
        }
    }

    // Posiciona o navio vertical
    if (linhaV + 3 <= 10) {
        sobreposicao = 0;
        for (i = 0; i < 3; i++) {
            if (tabuleiro[linhaV + i][colunaV] != 0)
                sobreposicao = 1;
        }
        if (sobreposicao == 0) {
            for (i = 0; i < 3; i++)
                tabuleiro[linhaV + i][colunaV] = navioVertical[i];
        }
    }

    // Posiciona o primeiro navio diagonal 
    if (linhaD1 + 3 <= 10 && colunaD1 + 3 <= 10) {
        for (i = 0; i < 3; i++) {
            tabuleiro[linhaD1 + i][colunaD1 + i] = navioDiagonal1[i];
        }
    }

    // Posiciona o segundo navio diafonal
    if (linhaD2 + 3 <= 10 && colunaD2 - 2 >= 0) {
        for (i = 0; i < 3; i++) {
            tabuleiro[linhaD2 + i][colunaD2 - i] = navioDiagonal2[i];
        }
    }

    // === Função para aplicar habilidades ao tabuleiro ===
    // Cada matriz 5x5 é centrada no ponto de origem
    int habilidade, linhaBase, colunaBase;
    int k, l;

    // === APLICAR CONE ===
    for (k = 0; k < 5; k++) {
        for (l = 0; l < 5; l++) {
            if (cone[k][l] == 1) {
                linhaBase = origemConeL - 2 + k;
                colunaBase = origemConeC - 2 + l;
                if (linhaBase >= 0 && linhaBase < 10 && colunaBase >= 0 && colunaBase < 10) {
                    if (tabuleiro[linhaBase][colunaBase] == 0)
                        tabuleiro[linhaBase][colunaBase] = 5;
                }
            }
        }
    }

    // === APLICAR CRUZ ===
    for (k = 0; k < 5; k++) {
        for (l = 0; l < 5; l++) {
            if (cruz[k][l] == 1) {
                linhaBase = origemCruzL - 2 + k;
                colunaBase = origemCruzC - 2 + l;
                if (linhaBase >= 0 && linhaBase < 10 && colunaBase >= 0 && colunaBase < 10) {
                    if (tabuleiro[linhaBase][colunaBase] == 0)
                        tabuleiro[linhaBase][colunaBase] = 5;
                }
            }
        }
    }

    // === APLICAR OCTAEDRO ===
    for (k = 0; k < 5; k++) {
        for (l = 0; l < 5; l++) {
            if (octaedro[k][l] == 1) {
                linhaBase = origemOctL - 2 + k;
                colunaBase = origemOctC - 2 + l;
                if (linhaBase >= 0 && linhaBase < 10 && colunaBase >= 0 && colunaBase < 10) {
                    if (tabuleiro[linhaBase][colunaBase] == 0)
                        tabuleiro[linhaBase][colunaBase] = 5;
                }
            }
        }
    }

    // === EXIBIR TABULEIRO FINAL ===
    printf("\n=== TABULEIRO DE BATALHA NAVAL COM HABILIDADES ===\n\n");
    printf("Legenda: 0=Água  3=Navio  5=Habilidade\n\n");

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (tabuleiro[i][j] == 0)
                printf(" 0 "); // água
            else if (tabuleiro[i][j] == 3 || tabuleiro[i][j] == 4)
                printf(" 3 "); // navio
            else if (tabuleiro[i][j] == 5)
                printf(" 5 "); // área de habilidade
            else
                printf(" 0 "); // segurança
        }
        printf("\n");
    }

    return 0;
}
