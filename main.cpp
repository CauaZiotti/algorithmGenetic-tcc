//compilar -> g++ -std=c++11 -O3 main.cpp Crono.cpp -o teste.exe
//rodar -> .\teste.exe
//rodar todas inst -> powershell -ExecutionPolicy Bypass -File .\rodar.ps1
#include <iostream>
#include "instancia.h"
#include "solucao.h"
#include "Crono.h"
#include <cmath>

#define TAMANHO_POPULACAO 100
#define TAXA_MUTACAO 0.05
#define TAXA_ELITISMO 0.01 //(0.1 = 10%, 0.05 = 5%)
#define NUM_GERACOES 10 //não utilizado
#define TEMPO_LIMITE 300 //em segundos

int main(int argc, char** argv){
    unsigned int seed = Crono::getRandom();
    printf("seed usada: %u\n", seed);
    srand(seed);

    string arquivo = (argc > 1) ? argv[1] : "instancias/138.nsp";

    char config[32]; //nome da config pop + mut -> coluna nova
    sprintf(config, "p%d_m%g", TAMANHO_POPULACAO, TAXA_MUTACAO); //ex 'p50_m0.001'

    Instancia inst;
    inst.ler(arquivo);

    Populacao pop(&inst, TAMANHO_POPULACAO);

    int tamanho_elite = (int)ceil(TAMANHO_POPULACAO * TAXA_ELITISMO);
    if (tamanho_elite < 1){
        tamanho_elite = 1;
    }

    Solucao melhor_atual = pop.individuos[pop.melhorIndice()]; //estou pegando o melhor indivíduo da pop atual para começar

    Crono crono;
    crono.resetAndRun();

    int geracao = 0;
    int geracao_melhor = 0; //geração em que o melhor_atual foi encontrado

    FILE* teste = fopen("convergencia.csv", "r");
    bool arquivo_novo = (teste == NULL); //se não conseguiu abrir, o arquivo ainda não existe
    if (teste != NULL){
        fclose(teste);
    }

    FILE* conv = fopen("convergencia.csv", "a"); //curva de convergência (melhor a cada 100 gerações)
    if (conv != NULL){
        if (arquivo_novo){
            fprintf(conv, "inst;geracao;melhor\n"); //cabeçalho só na primeira vez
        }
        fprintf(conv, "%s;%d;%.2f\n", arquivo.c_str(), 0, melhor_atual.vlr_fitness); //ponto inicial
    }

    while(crono.getTime() < TEMPO_LIMITE){
        Populacao nova_pop(&inst, 0);

        //aplicando o elitismo -> melhor da pop vai ir direto pra prox
        //nova_pop.individuos.push_back(pop.individuos[pop.melhorIndice()]);
        vector<int> elite = pop.melhoresIndices(tamanho_elite);
        for(int e = 0; e < (int)elite.size(); e++){
            nova_pop.individuos.push_back(pop.individuos[elite[e]]); //cópia sem cruzamento e mutação
        }

        while((int)nova_pop.individuos.size() < TAMANHO_POPULACAO){
            // for (int i=0; i<pop.individuos.size(); i++){
            //     //printf("individuo %d - fitness: %f\n", i, pop.individuos[i].vlr_fitness);
            // }
            // printf("melhor: %f\n", pop.melhor());
            // printf("media: %f\n", pop.media());

            int pai = pop.torneio(); //2 é a quantidade de indivíduos que quero comparar para selecionar
            int mae = pop.torneio();
            // printf("fitness pai: %f\n", pop.individuos[pai].vlr_fitness);
            // printf("fitness mae: %f\n", pop.individuos[mae].vlr_fitness);

            //Solucao filho = pop.cruzamento(pai, mae);
            // printf("fitness filho: %f\n", filho.vlr_fitness);
            
            vector<Solucao> filhos = pop.cruzamento_dois_pontos(pai, mae);


            for (int f = 0; f < (int)filhos.size(); f++){
                if((int)nova_pop.individuos.size() >= TAMANHO_POPULACAO){ //verifica se a pop está completa
                    break; //pop cheia 
                }
                filhos[f].mutacao(TAXA_MUTACAO); //cada filho sofre a sua mutacao
                nova_pop.individuos.push_back(filhos[f]);
            }

        }
        pop = nova_pop; //sobrescreve a populacao old pela new

        Solucao melhor_geracao = pop.individuos[pop.melhorIndice()]; //pega o melhor indíviduo da geração atual
        if (melhor_geracao.vlr_fitness < melhor_atual.vlr_fitness){ //verifica se ele é melhor que o último melhor atual 
            melhor_atual = melhor_geracao; //se for, vira o novo melhor_atual
            geracao_melhor = geracao + 1; //+1 porque o geracao++ vem logo depois
        }

        geracao++; //só para fins de debug
         
        if (geracao % 100 == 0){ 
            printf("%d, %f, %f\n", geracao, melhor_atual.vlr_fitness, pop.melhor()); //printa aqui o melhor encontrado até agora não o melhor do momento
            if (conv != NULL){
                fprintf(conv, "%s;%d;%.2f\n", arquivo.c_str(), geracao, melhor_atual.vlr_fitness);
            }
            //printf("geracao %d - melhor: %f - media: %f\n", geracao, pop.melhor(), pop.media());
        }

    }
    crono.stop();
    printf("\ntempo total: %s\n", crono.getTimeStr().c_str());
    printf("total de geracoes executadas: %d\n", geracao);
    printf("\nresultado final - melhor: %f\n", melhor_atual.vlr_fitness); //aterado para mostrar o vlr do melhor de todas as gerações
    
    // printf("=== PAI (indice %d) ===\n", pai);
    // pop.individuos[pai].print();

    // printf("=== MAE (indice %d) ===\n", mae);
    // pop.individuos[mae].print();

    // printf("=== FILHO ===\n");
    // filho.print();
    

    if (conv != NULL){
        fclose(conv);
    }

    // FILE* csv = fopen("resultados.csv", "a"); //"a" = adiciona no final sem apagar o que já existe
    // if (csv != NULL){
    //     fprintf(csv, "%s;%u;%d;%.2f;%.2f;%d;%d;%.2f;%.2f;%.0f;%.0f;%.0f\n",
    //             arquivo.c_str(), seed, geracao, crono.getTime(),
    //             melhor_atual.vlr_fitness, geracao_melhor, melhor_atual.problemas,
    //             melhor_atual.s1, melhor_atual.s2,
    //             melhor_atual.h2, melhor_atual.h3, melhor_atual.h4);
    //     fclose(csv);
    // }


    return 0;
}