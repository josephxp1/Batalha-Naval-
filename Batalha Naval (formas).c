#include <stdio.h>
#include <stdlib.h>

#define TAM 10
#define TAM_HAB 5

int main() {
    int tabuleiro[TAM][TAM] = {0};

    // Posiciona dois navios manualmente
    tabuleiro[2][4] = 3;
    tabuleiro[3][4] = 3;
    tabuleiro[4][4] = 3;
    tabuleiro[6][1] = 3;
    tabuleiro[6][2] = 3;
    tabuleiro[6][3] = 3;

    int cone[TAM_HAB][TAM_HAB];
    int cruz[TAM_HAB][TAM_HAB];
    int losango[TAM_HAB][TAM_HAB];

    // Gera cone
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (j >= 2 - i && j <= 2 + i)
                cone[i][j] = 1;
            else
                cone[i][j] = 0;
        }
    }

    // Gera cruz
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (i == 2 || j == 2)
                cruz[i][j] = 1;
            else
                cruz[i][j] = 0;
        }
    }

    // Gera losango (octaedro)
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            if (abs(i - 2) + abs(j - 2) <= 2)
                losango[i][j] = 1;
            else
                losango[i][j] = 0;
        }
    }

    // Aplica habilidade cone no centro (1,4)
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            int x = 1 + i - 2;
            int y = 4 + j - 2;
            if (x >= 0 && x < TAM && y >= 0 && y < TAM) {
                if (cone[i][j] == 1 && tabuleiro[x][y] != 3)
                    tabuleiro[x][y] = 5;
            }
        }
    }

    // Aplica habilidade cruz no centro (6,2)
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            int x = 6 + i - 2;
            int y = 2 + j - 2;
            if (x >= 0 && x < TAM && y >= 0 && y < TAM) {
                if (cruz[i][j] == 1 && tabuleiro[x][y] != 3)
                    tabuleiro[x][y] = 5;
            }
        }
    }

    // Aplica habilidade losango no centro (7,7)
    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {
            int x = 7 + i - 2;
            int y = 7 + j - 2;
            if (x >= 0 && x < TAM && y >= 0 && y < TAM) {
                if (losango[i][j] == 1 && tabuleiro[x][y] != 3)
                    tabuleiro[x][y] = 5;
            }
        }
    }

    // Imprime tabuleiro
    printf("\nTabuleiro:\n\n");
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (tabuleiro[i][j] == 0) printf("~ ");
            else if (tabuleiro[i][j] == 3) printf("N ");
            else if (tabuleiro[i][j] == 5) printf("* ");
        }
        printf("\n");
    }

    return 0;
}
