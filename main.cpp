//compilar -> g++ -std=c++11 main.cpp Crono.cpp -o teste.exe
//rodar -> .\teste.exe
#include <iostream>
#include "instancia.h"
#include "solucao.h"
#include "Crono.h"

#define TAMANHO_POPULACAO 10
#define TAXA_MUTACAO 0.05
#define NUM_GERACOES 10
#define TEMPO_LIMITE 300 //em segundos

int main(int argc, char** argv){
    unsigned int seed = Crono::getRandom();
    printf("seed usada: %u\n", seed);
    srand(seed);

    string arquivo = "instancias/25.nsp";
    Instancia inst;
    inst.ler(arquivo);

    Populacao pop(&inst, TAMANHO_POPULACAO);

    Crono crono;
    crono.resetAndRun();

    int geracao = 0;
    while(crono.getTime() < TEMPO_LIMITE){
        Populacao nova_pop(&inst, 0);

        while((int)nova_pop.individuos.size() < TAMANHO_POPULACAO){
            for (int i=0; i<pop.individuos.size(); i++){
                printf("individuo %d - fitness: %f\n", i, pop.individuos[i].vlr_fitness);
            }
            // printf("melhor: %f\n", pop.melhor());
            // printf("media: %f\n", pop.media());

            int pai = pop.torneio(2); //2 é a quantidade de indivíduos que quero comparar para selecionar
            int mae = pop.torneio(2);
            // printf("fitness pai: %f\n", pop.individuos[pai].vlr_fitness);
            // printf("fitness mae: %f\n", pop.individuos[mae].vlr_fitness);

            Solucao filho = pop.cruzamento(pai, mae);
            // printf("fitness filho: %f\n", filho.vlr_fitness);

            filho.mutacao(TAXA_MUTACAO);
            //printf("fitness filho apos mutacao: %f\n", filho.vlr_fitness);

            nova_pop.individuos.push_back(filho);
        }
        pop = nova_pop; //sobrescreve a populacao old pela new
        geracao++; //só para fins de debug
   
        printf("geracao %d - melhor: %f - media: %f\n", geracao, pop.melhor(), pop.media());
    }
    crono.stop();
    printf("\ntempo total: %s\n", crono.getTimeStr().c_str());
    printf("total de geracoes executadas: %d\n", geracao);
    printf("\nresultado final - melhor: %f\n", pop.melhor());
    
    // printf("=== PAI (indice %d) ===\n", pai);
    // pop.individuos[pai].print();

    // printf("=== MAE (indice %d) ===\n", mae);
    // pop.individuos[mae].print();

    // printf("=== FILHO ===\n");
    // filho.print();
    
    return 0;
}