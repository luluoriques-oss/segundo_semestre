/*1. Construa um algoritmo que use recursividade para resolver 
o problema matemático da série de Pitágoras, sabendo que a série é
 1, 3, 6, 10, 15, 21, ... */




#include <stdio.h>
#include <stdlib.h>

void pitagoras(int n, int *soma);

int main(void){
    //variaveis
    int soma, limite;
    
  
    soma = 1;
    //entrada de dados
    printf("Digite o limite da série de Pitágoras: ");
    scanf("%i", &limite);
    // Exemplo: calcular os primeiros 6 termos da série

    pitagoras(limite, &soma);

    printf("O numero somado por ultimo foi: %i", soma);

    return 0;
}

void pitagoras(int n, int *soma){
    for(int i = 1; i <= n; i++){
        *soma += i;
    }
    return;
}