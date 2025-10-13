//Exercício 2 — Paralelizando um for simples
//a) Crie um vetor v de tamanho 100 e inicialize todos os elementos com o valor 1.
//b) Escreva um loop sequencial que soma todos os elementos.
//c) Refaça o loop com #pragma omp parallel for reduction(+:soma).
//d) Compare os resultados e explique por que a diretiva reduction é necessária.

#include <iostream>
#include <vector> //Cabeçalho utilizado para vetores
#include <omp.h>

int main() {

    const int N = 100; //Cria a constante N = 100 que indica o tamanho do vetor.
    std::vector<int> v(N, 1); //Cria um vetor de tamanho N (= 100) e todos os seus elementos irão iniciar com o valor 1.
    int soma = 0; //Variável soma criada para realizar a soma de todos os elementos dentro do loop.

    //Laço criado para realizar a soma de todos os elementos de cada um dos vetores. A soma irá ocorrer de forma sequencial tendo em vista que 
    //todo o loop é feito pela thread principal, sem auxílio de outras threads para trabalharem simultaneamente.
    for(int i = 0; i < N; i++){ 
        soma = soma + v[i];
    }

    std::cout << "Soma sequencial: " << soma << std::endl; //Exibe o resultado da soma realizado em sequência.

    int soma_par = 0; //Variável soma criada para realizar a soma em paralelo.
    
    //O #pragma omp parallel for reduction(+:soma_par) é uma diretiva utilizada para paralelizar loops de forma segura. O omp indica que deverá ser 
    //utilizado o OpenMP; o parallel for é responsável por dividir o loop for em várias threads, de modo a permitir a execução simultânea de somas; e
    //o reduction(+:soma_par) é usado para evitar erros na variável de soma, garantindo que cada thread some com segurança, visto que cria acumuladores 
    //privados por thread, evitando que uma thread sobreponha outra.
    #pragma omp parallel for reduction(+:soma_par)

    //Laço criado para realizar a soma em paralelo de todos os elementos de cada um dos vetores.
     for(int i = 0; i < N; i++){ 
        soma_par = soma_par + v[i];
    }

    std::cout << "Soma paralela: " << soma << std::endl; //Exibe o resultado da soma realizado em paralelo.

    return 0;
}