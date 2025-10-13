//Exercício 5 — Escalonamento
//Use novamente o cálculo de a[i] = x[i]^2 + y[i]^2 + z[i]^2, mas:
//a) Execute com schedule(static) e schedule(dynamic, 1000).
//b) Compare os tempos em diferentes quantidades de threads (2, 4, 8).
//c) Explique em quais situações static e dynamic são mais adequados.

#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    
    const int N = 1000000; //Cria a constante N = 1.000.000 que indica o tamanho do vetor.
    std::vector<int> x(N), y(N), z(N), a(N); //Cria os vetores x, y, z e a de tamanho N (= 1.000.000) com valores do tipo int.

    //Loop criado para incluir valores numéricos aos vetores.
    for (int i = 0; i < N; i++) {
        x[i] = i;
        y[i] = i * 2;
        z[i] = i * 3;
    }

    //Variável em forma de vetor para testar os diferentes números de threads
    int teste[] = {2, 4, 8};

    for (int t = 0; t < 3; t++) { //Loop para percorrer as três threads a serem testadas.
        int num_threads = teste[t]; //Seleciona o número de threads do atual teste.
        omp_set_num_threads(num_threads); //Determina o número de threads que o OpenMP deve usar na próxima região paralela.

        double tempo_inicial_static = omp_get_wtime(); //Calcula o tempo inicial da execução com escalonamento estático.
        
        //O pragma omp parallel for schedule(static) é uma diretiva utilizada para paralelizar o loop for, de modo a repatir as iterações das thread. No caso, o
        //schedule(static) define o modo como essas iterações dentro do loop serão divididas entre as threads, que serão distribuídas de forma igual entre as threads,
        //de modo a garantir que o tempo de execução entre elas seja a mesma, visto que foi solicitado a utilização do método static.
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < N; i++) //Loop criado para realizar o cálculo da expressão.
            a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
        double tempo_final_static = omp_get_wtime(); //Calcula o tempo final da execução com escalonamento estático.
        //Imprime o tempo final da execução com o static.
        std::cout << "Tempo com schedule(static) usando " << num_threads << " threads: " << (tempo_final_static - tempo_inicial_static) << " segundos\n";

        double tempo_inicial_dynamic = omp_get_wtime(); //Calcula o tempo inicial da execução com escalonamento dinâmico.
        
        //O omp parallel for schedule(dynamic, 1000) é uma diretiva utilizada para paralelizar o loops, nos quais as iterações são distribuídas entre as threads,
        //ou seja, as threads utilizam os blocos de iterações sob demanda, conforme forem terminando seus trabalhos. O 1000 refere-se ao tamanho do bloco, desta
        //forma, significa que cada thread realiza 1000 iterações por vez.
        #pragma omp parallel for schedule(dynamic, 1000)
        for (int i = 0; i < N; i++) //Loop criado para realizar o cálculo da expressão.
            a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
        double tempo_final_dynamic = omp_get_wtime();//Calcula o tempo final da execução com escalonamento dinâmico.
        //Imprime o tempo final da execução com o dynamic.
        std::cout << "Tempo com schedule(dynamic,1000) usando " << num_threads << " threads: " << (tempo_final_dynamic - tempo_inicial_dynamic) << " segundos\n";
    }

    //Resultados obtidos:
    //Tempo com schedule(static) usando 2 threads: 0.00119994 segundos
    //Tempo com schedule(dynamic,1000) usando 2 threads: 0.000546028 segundos
    //Tempo com schedule(static) usando 4 threads: 0.000611808 segundos
    //Tempo com schedule(dynamic,1000) usando 4 threads: 0.000606931 segundos
    //Tempo com schedule(static) usando 8 threads: 0.000724661 segundos
    //Tempo com schedule(dynamic,1000) usando 8 threads: 0.000644682 segundos

    //Assim, é possível perceber que o escalonamento dinâmico apresentou tempo ligeramente menores comparados com o static, especialmente quando foi utilizado
    //2 e 8 threads. Tal fato ocorre, pois o dynamic distribui melhor os blocos de iterações conforme cada thread a medida que termina cada um finaliza o trabalho.
    //O static é mais adequado quando todas as iterações do loop possuem custo semelhante, enquanto o dynamic é mais indicado para casos em que há variação no tempo 
    //de cada iteração, permitindo que threads mais rápidas assumam novas tarefas após concluírem suas parcelas iniciais.
    return 0;
}