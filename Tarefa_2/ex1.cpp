//Exercício 1 — “Hello World” Paralelo
//a) Crie uma região paralela com #pragma omp parallel.
//b) Cada thread deve imprimir uma mensagem indicando seu número (omp_get_thread_num()) e o total de threads (omp_get_num_threads()).
//c) Configure o programa para rodar com 4 threads.

#include <iostream> //Biblioteca de entrada/saída em C++
#include <omp.h> //É o cabeçalho do OpenMP, ou seja, responsável pela criação de código paralelo.

int main() {
    
    //O #pragma omp parallel cria a região paralela.
    //O num_threads(4) determina que o programa será rodado com 4 threads.
    #pragma omp parallel num_threads(4) 
    {
        int n_thread = omp_get_thread_num(); //Função que retorna o número da thread atual.
        int total = omp_get_num_threads(); //Função que informa o total de threads.
       
        #pragma omp critical //Utilizado para que as threads saiam organizadas. Cria uma seção crítica para que apenas uma thread por vez escreva no cout.
        {
        std::cout << "Hello from thread " << n_thread << " out of " << total << std::endl; //Imprime a saída
        }
    }

    return 0;
}