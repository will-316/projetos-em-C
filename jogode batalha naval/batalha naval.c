#include <stdio.h>

int main() {
    char tabuleiro[10][10];
    int linha, coluna;

    // agua e representado por '0'
    for (linha = 0; linha < 10; linha++) {
        for (coluna = 0; coluna < 10; coluna++) {
            tabuleiro[linha][coluna] = '0';
        }
    }

    // codigo das colunas
    printf("   ");
    for (coluna = 0; coluna < 10; coluna++) {
        printf(" %c ", 'A' + coluna);
    }
    printf("\n");

    // codigo das linhas 
    for (linha = 0; linha < 10; linha++) {
        printf("%2d ", linha + 1); 
        for (coluna = 0; coluna < 10; coluna++) {
            printf(" %c ", tabuleiro[linha][coluna]);
        }
        printf("\n");
    }

    return 0;
}
