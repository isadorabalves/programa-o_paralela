//Exercício 4 — Medindo tempo por thread
//Adapte o código do exercício anterior para:
//a) Medir e exibir o tempo total de execução.
//b) Medir e exibir o tempo gasto por cada thread.
//c) Mostrar quantas threads foram utilizadas no cálculo.

#include <iostream>
#include <vector>
#include <omp.h>

int main() {
   
    const int N = 1000000; //Cria a constante N = 1.000.000 que indica o tamanho do vetor.
    std::vector<int> x(N), y(N), z(N), a(N); //Cria os vetores x, y, z e a de tamanho N (= 1.000.000) com valores do tipo int.
    
    double tempo_inicial_par = omp_get_wtime(); //O omp_get_wtime() é usado para medir o tempo inicial da execução do código.
    std::vector<double> tempo_thread(omp_get_max_threads(), 0.0); //Vetor criado para calcular o tempo de execução em cada thread.
    int num_threads = 0; //Variável criada para calcular o número de threads utilizadas.

    #pragma omp parallel //O pragma omp parallel: diretiva utilizada para paralelizar.
    {
        double t_inicio = omp_get_wtime();  //Calcula o tempo de início da thread.

        //Função utilizada para retornar a quantidade de threads que estão sendo utilizadas dentro da região paralela.
        //Utiliza-se o single para evitar que todas as threads escreveriam em num_threads ao mesmo tempo.
        #pragma omp single
        num_threads = omp_get_num_threads();


        //O pragma omp parallel for schedule(static) é uma diretiva utilizada para paralelizar o loop for, de modo a repatir as iterações das thread. No caso, o
        //schedule(static) define o modo como essas iterações dentro do loop serão divididas entre as threads, que serão distribuídas de forma igual entre as threads,
        //de modo a garantir que o tempo de execução entre elas seja a mesma, visto que foi solicitado a utilização do método static.
        #pragma omp for schedule(static)
        for (int i = 0; i < N; i++) 
            a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];

        double t_fim = omp_get_wtime();  //Calcula tempo final da thread.
        tempo_thread[omp_get_thread_num()] = t_fim - t_inicio;
    }

    double tempo_final_par = omp_get_wtime(); //Usado para medir o tempo final da execução do código.
    std::cout << "Tempo paralelo: " << (tempo_final_par - tempo_inicial_par) << " segundos\n"; //Exibe o tempo total gasto pelo código em paralelo.
    std::cout << "Threads utilizadas: " << num_threads << "\n"; //Utilizado para monstrar a quantidade de threads usadas.

    //Loop criado para exibir tempo gasto por cada thread.
    for (int i = 0; i < num_threads; i++)
        std::cout << "Thread " << i << " tempo: " << tempo_thread[i] << " segundos\n";

    return 0;
}