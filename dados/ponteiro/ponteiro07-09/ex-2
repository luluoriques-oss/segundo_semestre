/*2. Implemente uma função recursiva em C ANSI
 que calcule o número de elementos pares em um vetor de inteiros. 
A função deve retornar a quantidade de elementos pares encontrados. 

R.: */
#include <stdio.h>
#include <stdlib.h>

int contarPares(int v[], int n, int pares);
 
int main(void) {
    //variaveis
    int numeros[10], soma, i, pares;
    //entrada de dados
    for(i = 0; i < 10; i++){
        printf("Digite o %i numero: ", i+1);
        scanf("%i", &numeros[i]);
    }
    pares = contarPares(numeros, 10, 0);
    printf("Quantidade de numeros pares encontrados: %i\n", pares);
    return 0;
}


int contarPares(int v[], int n, int pares) { 
 for(int i = 0; i < n; i++){
    if(v[i] % 2 == 0){
        return pares + 1;
    } else {
        continue;
    }
 }
    // Sua função aqui 

} 

 

