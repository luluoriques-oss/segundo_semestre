#include <stdio.h>

int maiorValor(int v[], int n);

int main() {
    //variaveis
    int v[5];
    int i;
    int maior;


    //entrada de dados
    printf("Digite 5 numeros inteiros:\n");

    for (i = 0; i < 5; i++) {
        printf("Numero %d: ", i + 1);
        scanf("%d", &v[i]);
    }

    //processamento
    maior = maiorValor(v, 5);

    //saida de dados
    printf("\n\nMaior valor: %d\n", maior);

    return 0;
}

//função
int maiorValor(int v[], int n) {
    if (n == 1) {
        return v[0];
    }
    int maior = maiorValor(v, n - 1);

    if (v[n - 1] > maior) {
        return v[n - 1];
    }

    return maior;
}