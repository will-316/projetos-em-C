#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ROWS 8
#define COLS 8

/* Representação:
   maiúsculas = peças brancas, minúsculas = peças pretas
   K/k = rei, Q/q = dama, R/r = torre, B/b = bispo, N/n = cavalo, P/p = peão
   '.' = casa vazia
*/

void init_board(char board[ROWS][COLS]) {
    const char *start[8] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            board[r][c] = start[r][c];
}

void print_board(char board[ROWS][COLS]) {
    printf("  a b c d e f g h\n");
    for (int r = 0; r < ROWS; r++) {
        printf("%d ", 8 - r);
        for (int c = 0; c < COLS; c++) {
            printf("%c ", board[r][c]);
        }
        printf("%d\n", 8 - r);
    }
    printf("  a b c d e f g h\n");
}

int in_bounds(int r, int c) {
    return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

int notation_to_idx(const char *pos, int *r, int *c) {
    if (strlen(pos) != 2) return 0;
    char file = pos[0];
    char rank = pos[1];
    if (file < 'a' || file > 'h') return 0;
    if (rank < '1' || rank > '8') return 0;
    *c = file - 'a';
    *r = 8 - (rank - '0');
    return 1;
}


int is_white(char p) {
    return p >= 'A' && p <= 'Z';
}

int is_black(char p) {
    return p >= 'a' && p <= 'z';
}

int validate_basic_move(char board[ROWS][COLS], int r1, int c1, int r2, int c2, int white_turn, char *err) {
    if (!in_bounds(r1,c1) || !in_bounds(r2,c2)) {
        sprintf(err, "Posição fora do tabuleiro.");
        return 0;
    }
    char p = board[r1][c1];
    if (p == '.') {
        sprintf(err, "Não há peça na posição de origem.");
        return 0;
    }
    if (white_turn) {
        if (!is_white(p)) {
            sprintf(err, "É turno das brancas. Escolha uma peça branca.");
            return 0;
        }
        if (is_white(board[r2][c2])) {
            sprintf(err, "Não pode mover para uma casa ocupada por sua própria peça.");
            return 0;
        }
    } else {
        if (!is_black(p)) {
            sprintf(err, "É turno das pretas. Escolha uma peça preta.");
            return 0;
        }
        if (is_black(board[r2][c2])) {
            sprintf(err, "Não pode mover para uma casa ocupada por sua própria peça.");
            return 0;
        }
    }
    return 1;
}

void make_move(char board[ROWS][COLS], int r1, int c1, int r2, int c2) {
    board[r2][c2] = board[r1][c1];
    board[r1][c1] = '.';
}

int king_alive(char board[ROWS][COLS], int white) {
    char target = white ? 'K' : 'k';
    for (int r=0;r<ROWS;r++)
        for (int c=0;c<COLS;c++)
            if (board[r][c] == target) return 1;
    return 0;
}

int main() {
    char board[ROWS][COLS];
    init_board(board);

    int white_turn = 1; 
    char input[64];
    char origem[8], destino[8];
    int r1, c1, r2, c2;
    char err[128];

    printf("jogo de xadrez\n");
    printf("Entrada: use o formato 'e2 e4' (origem destino). Digite 'sair' para encerrar.\n\n");

    do {
        print_board(board);
        if (white_turn) printf("Turno: Brancas (MAIUSCULAS)\n");
        else printf("Turno: Pretas (minúsculas)\n");

       
        do {
            printf("Digite seu lance: ");
            if (!fgets(input, sizeof(input), stdin)) {
                printf("\nEntrada encerrada.\n");
                return 0;
            }
           
            input[strcspn(input, "\r\n")] = 0;
            if (strcmp(input, "sair") == 0) {
                printf("Jogo finalizado pelo usuário.\n");
                return 0;
            }

            int parts = sscanf(input, "%7s %7s", origem, destino);
            if (parts != 2) {
                printf("Formato inválido. Exemplo válido: e2 e4\n");
                continue;
            }

          
            if (!notation_to_idx(origem, &r1, &c1)) {
                printf("Origem inválida. Use a-h e 1-8.\n");
                continue;
            }
            if (!notation_to_idx(destino, &r2, &c2)) {
                printf("Destino inválido. Use a-h e 1-8.\n");
                continue;
            }

            if (!validate_basic_move(board, r1, c1, r2, c2, white_turn, err)) {
                printf("Movimento inválido: %s\n", err);
                continue;
            }

            if (r1 == r2 && c1 == c2) {
                printf("Origem e destino iguais.\n");
                continue;
            }
            break;

        } while (1); 
      
        make_move(board, r1, c1, r2, c2);
        if (!king_alive(board, 1)) {
            print_board(board);
            printf("Rei branco (K) capturado. Pretas vencem!\n");
            break;
        }
        if (!king_alive(board, 0)) {
            print_board(board);
            printf("Rei preto (k) capturado. Brancas vencem!\n");
            break;
        }
        white_turn = !white_turn;
    } while (1); 

    printf("Obrigado por jogar! Até mais.\n");
    return 0;
}

