#ifndef __POPULACAO_H__
#define __POPULACAO_H__

#include <vector>
#include "instancia.h"
#include "solucao.h"

using namespace std;

struct Populacao{ //classe população - ponteiro apontando para a instância e um vector para guardar a solução
    vector<Solucao> individuos;
    Instancia* inst;

    Populacao(Instancia* inst, int tamanho){ //construtor da população
        this->inst = inst;
        for (int i=0; i < tamanho; i++){
            individuos.push_back(Solucao(inst));
        }
    }

    double melhor(){ //faz o cálculo do melhor valor das solucoes da população
        double melhor = individuos[0].vlr_fitness;
        double vlr_atual = 0;

        for (int i=0; i<individuos.size(); i++){
            vlr_atual = individuos[i].vlr_fitness;
            if (vlr_atual < melhor){
                melhor = vlr_atual;
            }
        }
        return melhor;
    }

    double pior(){ //faz o cálculo do pior valor das solucoes da população
        double pior = individuos[0].vlr_fitness;
        double vlr_atual = 0;
        
        for (int i=0; i<individuos.size(); i++){
            vlr_atual = individuos[i].vlr_fitness;
            if (vlr_atual > pior){
                pior = vlr_atual;
            }
        }
        return pior;
    }

    double media(){ //faz o cálculo do valor médio das solucoes da população
        double valor = 0;
        double vlr_media = 0;

        for (int i=0; i<individuos.size(); i++){
            valor += individuos[i].vlr_fitness;
        }
        
        vlr_media = valor / individuos.size();

        return vlr_media;
    }
};

#endif