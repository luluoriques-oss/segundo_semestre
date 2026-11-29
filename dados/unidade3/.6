
#include <stdio.h>
#define TAM 1000


int buscaSequencial(int v[], int tamanho, int valor, int *comparacoes); 

int buscaBinaria(int v[], int tamanho, int valor, int *comparacoes); 



int main(void) {

    int v[TAM];
    int i, valor, posicao;
    int compSequencial, compBinaria;

    //Preenche o vetor 
    for (i = 0; i < TAM; i++) {
        v[i] = i;
    }

    printf("COMPARACAO ENTRE AS BUSCAS\n\n");
    printf("%-12s %-18s %-18s\n",
           "Valor", "Busca sequencial", "Busca binaria");

    
    valor = 0;

    buscaSequencial(v, TAM, valor, &compSequencial);
    buscaBinaria(v, TAM, valor, &compBinaria);

    printf("%-12d %-18d %-18d\n",
           valor, compSequencial, compBinaria);

    
    valor = 999;

    buscaSequencial(v, TAM, valor, &compSequencial);
    buscaBinaria(v, TAM, valor, &compBinaria);

    printf("%-12d %-18d %-18d\n",
           valor, compSequencial, compBinaria);

    valor = 1000;

    posicao = buscaSequencial(
        v, TAM, valor, &compSequencial
    );

    buscaBinaria(v, TAM, valor, &compBinaria);

    printf("%-12d %-18d %-18d\n",
           valor, compSequencial, compBinaria);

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


int buscaBinaria(int v[], int tamanho, int valor, int *comparacoes){
    int inicio = 0;
    int fim = tamanho - 1;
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