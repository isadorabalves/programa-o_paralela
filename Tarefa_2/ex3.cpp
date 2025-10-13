//Exercício 3 — Expressão Vetorial
//Implemente a expressão: a[i] = x[i]^2 + y[i]^2 + z[i]^2 para vetores de tamanho 1.000.000.
//a) Faça a versão sequencial.
//b) Paralelize com #pragma omp parallel for schedule(static).
//c) Mostre o tempo total de execução em cada versão.

#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    
    const int N = 1000000; //Cria a constante N = 1.000.000 que indica o tamanho do vetor.
    std::vector<int> x(N), y(N), z(N), a(N); //Cria os vetores x, y, z e a de tamanho N (= 1.000.000) com valores do tipo int.

    //Loop criado para incluir valores numéricos aos vetores.
    for (int i = 0; i < N; i++) 
    {
        x[i] = i;
        y[i] = i * 2;
        z[i] = i * 3;
    }
    
    double tempo_inicial_seq = omp_get_wtime(); //O omp_get_wtime() é uma função do OpenMP usado para retornar o tempo em segundos. Aqui, é o tempo inicial antes
    //de executar o código.
    for (int i = 0; i < N; ++i) //Loop criado para realizar o cálculo da expressão.
        a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
    double tempo_final_seq = omp_get_wtime(); //O omp_get_wtime() é utilizado para retornar o tempo final, após ter executado o código.
    std::cout << "Tempo sequencial: " << (tempo_final_seq - tempo_inicial_seq) << " segundos\n"; //Imprime o tempo de execução na forma sequencial.
    
    double tempo_inicial_par = omp_get_wtime(); //O omp_get_wtime() é usado para medir o tempo inicial.
    //O pragma omp parallel for schedule(static) é uma diretiva utilizada para paralelizar o loop for, de modo a repatir as iterações das thread. No caso, o
    //schedule(static) define o modo como essas iterações dentro do loop serão divididas entre as threads, que serão distribuídas de forma igual entre as threads,
    //de modo a garantir que o tempo de execução entre elas seja a mesma, visto que foi solicitado a utilização do método static.
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < N; i++) //Loop criado para realizar o cálculo da expressão.
        a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
    double tempo_final_par = omp_get_wtime(); //O omp_get_wtime() é usado para medir o tempo final.
    std::cout << "Tempo paralelo: " << (tempo_final_par - tempo_inicial_par) << " segundos\n"; //Imprime o tempo de execução ocorrido em paralelo.

    //Após a execução do programa obteve-se o seguinte resultado:
    //Tempo sequencial: 0.000520521 segundos
    //Tempo paralelo: 0.000688955 segundos
    //No caso concreto, o programa não apresentou ganho de desempenho com a paralelização. Uma possível causa é o fato de o volume de trabalho 
    //ser relativamente pequeno. Quando o conjunto de operações é simples e rápido de executar, o tempo gasto na criação e gerenciamento das threads 
    //pode ser maior do que o tempo necessário para realizar o cálculo de forma sequencial.
    
    return 0;
}