
#include <stdio.h>


#define TAM 10


//funções
void bubbleSort(int v[]); 

int buscaBinariaRecursiva(int v[], int inicio, int fim, int valor, int *chamadas); 



int main(void) {

    //variáveis
    int v[TAM];
    int i, valor, posicao, chamadas = 0;

    for (i = 0; i < TAM; i++) {
        printf("Digite o %d numero: ", i + 1);
        scanf("%d", &v[i]);
    }

    bubbleSort(v);

    //saída do vetor ordenado
    printf("\nVetor ordenado:\n");
    for (i = 0; i < TAM; i++) {
        printf("%d ", v[i]);
    }

    printf("\n\nDigite o valor que deseja pesquisar: ");
    scanf("%d", &valor);

    posicao = buscaBinariaRecursiva(
        v, 0, TAM - 1, valor, &chamadas
    );

    if (posicao != -1) {
        printf("Valor encontrado na posicao %d.\n",
               posicao + 1);
    } else {
        printf("Valor nao encontrado.\n");
    }
    
    //saída
    printf("Chamadas realizadas: %d\n", chamadas);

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

int buscaBinariaRecursiva(int v[], int inicio, int fim, int valor, int *chamadas){
    int meio;

    (*chamadas)++;

    if (inicio > fim) {
        return -1;
    }

    meio = (inicio + fim) / 2;

    if (v[meio] == valor) {
        return meio;
    }

    if (valor < v[meio]) {
        return buscaBinariaRecursiva(
            v, inicio, meio - 1, valor, chamadas
        );
    } else {
        return buscaBinariaRecursiva(
            v, meio + 1, fim, valor, chamadas
        );
    }
}