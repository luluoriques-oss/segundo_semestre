
#include <stdio.h>

#define TAM 10

void buscaSequencial(int v[], int valor); 

    

int main(void) {
    int v[TAM];
    int valor;
    int i;

    for (i = 0; i < TAM; i++) {
        printf("Digite o %d numero: ", i + 1);
        scanf("%d", &v[i]);
    }

    printf("Digite o valor que deseja pesquisar: ");
    scanf("%d", &valor);

    buscaSequencial(v, valor);

    return 0;
}


void buscaSequencial(int v[], int valor){
    int i;
    int comparacoes = 0;
    int ocorrencias = 0;

    for (i = 0; i < TAM; i++) {
        comparacoes++;

        if (v[i] == valor) {
            ocorrencias++;

            printf("Valor encontrado na posicao %d.\n",
                   i + 1);
        }
    }

    if (ocorrencias == 0) {
        printf("\nValor nao encontrado.\n");
    } else {
        printf("\nO valor aparece %d vez(es).\n",
               ocorrencias);
    }

    printf("Total de comparacoes: %d\n", comparacoes);
}