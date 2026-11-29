
#include <stdio.h>

#define TAM 10

void bubbleSort(int v[]); 

int buscaBinaria(int v[], int valor, int *comparacoes); 

int main(void) {
    int v[TAM];
    int i, valor, posicao, comparacoes;

    for (i = 0; i < TAM; i++) {
        printf("Digite o %d numero: ", i + 1);
        scanf("%d", &v[i]);
    }

    bubbleSort(v);

    printf("\nVetor ordenado:\n");
    for (i = 0; i < TAM; i++) {
        printf("%d ", v[i]);
    }

    printf("\n\nDigite o valor que deseja pesquisar: ");
    scanf("%d", &valor);

    posicao = buscaBinaria(v, valor, &comparacoes);

    if (posicao != -1) {
        printf("Valor encontrado na posicao %d do vetor ordenado.\n",
               posicao + 1);
    } else {
        printf("Valor nao encontrado.\n");
    }

    printf("Comparacoes realizadas: %d\n", comparacoes);

    return 0;
}

void bubbleSort(int v[]){
    int i, n, aux, troca;

    n = 1;
    troca = 1;

    while (n <= TAM && troca == 1) {
        troca = 0;

        for (i = 0; i < TAM - 1; i++) {
            if (v[i] > v[i + 1]) {
                troca = 1;

                aux = v[i];
                v[i] = v[i + 1];
                v[i + 1] = aux;
            }
        }

        n++;
    }
}


int buscaBinaria(int v[], int valor, int *comparacoes){
    int inicio = 0;
    int fim = TAM - 1;
    int meio;

    *comparacoes = 0;

    while (inicio <= fim) {
        meio = (inicio + fim) / 2;

        (*comparacoes)++;
        if (v[meio] == valor) {
            return meio;
        }

        (*comparacoes)++;
        if (valor < v[meio]) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }

    return -1;
}