
#include <stdio.h>

#define TAM 1000

int buscaSequencial(int v[], int tamanho, int valor, int *comparacoes);


int main(void) {
    int v[TAM];
    int i;
    int posicao;
    int comparacoes;

    /* Preenchimento do vetor de 0 a 999 */
    for (i = 0; i < TAM; i++) {
        v[i] = i;
    }

    /* Busca do primeiro elemento */
    posicao = buscaSequencial(v, TAM, 0, &comparacoes);

    printf("Busca do primeiro elemento (0):\n");
    printf("Posicao: %d\n", posicao + 1);
    printf("Comparacoes: %d\n\n", comparacoes);

    /* Busca do ultimo elemento */
    posicao = buscaSequencial(v, TAM, 999, &comparacoes);

    printf("Busca do ultimo elemento (999):\n");
    printf("Posicao: %d\n", posicao + 1);
    printf("Comparacoes: %d\n\n", comparacoes);

    /* Busca de um valor inexistente */
    posicao = buscaSequencial(v, TAM, 1000, &comparacoes);

    printf("Busca de um valor ausente (1000):\n");

    if (posicao == -1) {
        printf("Valor nao encontrado.\n");
    }

    printf("Comparacoes: %d\n", comparacoes);

    return 0;
}


int buscaSequencial(int v[], int tamanho, int valor, int *comparacoes){
    int i;

    *comparacoes = 0;

    for (i = 0; i < tamanho; i++) {
        (*comparacoes)++;

        if (v[i] == valor) {
            return i;
        }
    }

    return -1;
}
