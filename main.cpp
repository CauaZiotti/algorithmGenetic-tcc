//compilar -> g++ -std=c++11 -O3 main.cpp Crono.cpp -o teste.exe
//rodar -> .\teste.exe [instancia] [populacao] [mutacao] [elitismo] [arquivo_saida]
//   ex: .\teste.exe instancias/138.nsp 700 0.05 0.01 testes/convergencia.csv
//   argumentos omitidos usam os valores padrão abaixo
//rodar todas inst -> powershell -ExecutionPolicy Bypass -File .\rodar.ps1
//rodar todas inst -> powershell -ExecutionPolicy Bypass -File .\rodar_configs.ps1
#include <iostream>
#include "instancia.h"
#include "solucao.h"
#include "Crono.h"
#include <cmath>
#include <cstdlib>

//valores padrão (usados quando não vêm por argumento)
#define TAMANHO_POPULACAO_PADRAO 700 
#define TAXA_MUTACAO_PADRAO 0.5
#define TAXA_ELITISMO_PADRAO 0.01 //(0.1 = 10%, 0.05 = 5%)
#ifndef TEMPO_LIMITE
#define TEMPO_LIMITE 300 //em segundos
#endif

int main(int argc, char** argv){
    unsigned int seed = Crono::getRandom();
    printf("seed usada: %u\n", seed);
    srand(seed);

    string arquivo = (argc > 1) ? argv[1] : "instancias/138.nsp";
    int TAMANHO_POPULACAO = (argc > 2) ? atoi(argv[2]) : TAMANHO_POPULACAO_PADRAO;
    double TAXA_MUTACAO = (argc > 3) ? atof(argv[3]) : TAXA_MUTACAO_PADRAO;
    double TAXA_ELITISMO = (argc > 4) ? atof(argv[4]) : TAXA_ELITISMO_PADRAO;
    string arquivo_saida = (argc > 5) ? argv[5] : "convergencia.csv";

    printf("config: pop=%d mut=%g elit=%g saida=%s\n", TAMANHO_POPULACAO, TAXA_MUTACAO, TAXA_ELITISMO, arquivo_saida.c_str());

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

    FILE* teste = fopen(arquivo_saida.c_str(), "r");
    bool arquivo_novo = (teste == NULL); //se não conseguiu abrir, o arquivo ainda não existe
    if (teste != NULL){
        fclose(teste);
    }

    FILE* conv = fopen(arquivo_saida.c_str(), "a"); //curva de convergência (melhor a cada 100 gerações)
    if (conv != NULL){
        if (arquivo_novo){
            fprintf(conv, "inst;geracao;melhor\n"); //cabeçalho só na primeira vez
        }
        fprintf(conv, "%s;%d;%.2f\n", arquivo.c_str(), 0, melhor_atual.vlr_fitness); //ponto inicial
    }

    while(crono.getTime() < TEMPO_LIMITE){
        Populacao nova_pop(&inst, 0);

        //aplicando o elitismo -> melhor da pop vai ir direto pra prox
        vector<int> elite = pop.melhoresIndices(tamanho_elite);
        for(int e = 0; e < (int)elite.size(); e++){
            nova_pop.individuos.push_back(pop.individuos[elite[e]]); //cópia sem cruzamento e mutação
        }

        while((int)nova_pop.individuos.size() < TAMANHO_POPULACAO){

            int pai = pop.torneio(); 
            int mae = pop.torneio();
            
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

        geracao++; 
         
        if (geracao % 100 == 0){ 
            printf("%d, %f, %f\n", geracao, melhor_atual.vlr_fitness, pop.melhor()); //printa aqui o melhor encontrado até agora não o melhor do momento
            if (conv != NULL){
                fprintf(conv, "%s;%d;%.2f\n", arquivo.c_str(), geracao, melhor_atual.vlr_fitness);
            }
        }

    }
    crono.stop();
    printf("\ntempo total: %s\n", crono.getTimeStr().c_str());
    printf("total de geracoes executadas: %d\n", geracao);
    printf("\nresultado final - melhor: %f\n", melhor_atual.vlr_fitness); //alterado para mostrar o vlr do melhor de todas as gerações
    
    if (conv != NULL){
        fclose(conv);
    }

    return 0;
}