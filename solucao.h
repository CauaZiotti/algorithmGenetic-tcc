#ifndef __SOLUCAO_H__
#define __SOLUCAO_H__

#include <string>
#include <stdio.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>

#include "instancia.h"

#define MANHA 0
#define TARDE 1
#define NOITE 2
#define FOLGA 3
#define THETA 100000
#define PI 0.46
#define LAMBDA 0.54



using namespace std;

struct Solucao{

	vector< vector<int> > schedule;   /// dia por turno
	Instancia* inst;
	double vlr_fitness;
	int problemas;

	double s1;
	double s2;
	double h2;
	double h3;
	double h4;



	Solucao(Instancia* inst){
		s1 = 0;
		s2 = 0;
		h2 = 0;
		h3 = 0;
		h4 = 0;
		problemas = 0;
		vlr_fitness = 0;


		this->inst = inst;

		int nurses = inst->nurses;
		int days = inst->days;
		int shifts = inst->shifts;

        for (int n=0; n<nurses;n++){
        	schedule.push_back(vector<int>());
        	schedule[n].resize(days, 0);
        	for (int d = 0; d < days; d++){
        		schedule[n][d] = rand() % shifts ; //preenche aleatóriamente a escala
           }
        }

        fitness();

	}

	void print(){
		int nurses = inst->nurses;
		int days = inst->days;
		int shifts = inst->shifts;

        for (int n=0; n<nurses;n++){

        	for (int d = 0; d < days; d++){
				printf("%d ", schedule[n][d]);            }
            printf("\n");
        }

        printf(" problemas: %d \n",problemas);
        printf(" custo: %f \n",vlr_fitness);
        printf(" s1: %f \n",s1);
        printf(" s2: %f \n",s2);
        printf(" h2: %f \n",h2);
        printf(" h3: %f \n",h3);
        printf(" h4: %f \n",h4);

	}


	void fitness(){
		vlr_fitness = 0;
		problemas = 0;

        
		// restrição s1
		s1 = 0;
		for (int n=0; n<inst->nurses;n++){
        	for (int d = 0; d < inst->days; d++){
				int shift = schedule[n][d];
				s1+= inst->preference[n][d][shift];
			}           
        }

       


        // restrição s2
       s2 = 0;

       for(int d=0; d < inst->days; d++){  // perecorrendo os dias
        	for (int s=0; s< inst->shifts; s++){ //percorrendo os turnos
        		int cont = 0;					
        		// contando o numero de infermeiros do turno S
        		for (int n = 0; n< inst->nurses; n++){
	        		int shift = schedule[n][d];

	        		if(shift == s)  
	        			cont++;	        		  	
	        	}
	        	if(cont > inst->coverage[d][s]){    // verifica se é maior que a corbertura
	        		int custo = cont - inst->coverage[d][s];
	        		s2 += custo*custo;   // valor quadratico
	        	}	
        	}
	    }


	     

	    // Restrição H1 satisfeita

	    // Restrição H2
	    h2 = 0;
	    for(int d=0; d < inst->days; d++){  // perecorrendo os dias
        	for (int s=0; s< inst->shifts; s++){ //percorrendo os turnos
        		int cont = 0;					
        		// contando o numero de infermeiros do turno S
        		for (int n = 0; n< inst->nurses; n++){
	        		int shift = schedule[n][d];

	        		if(shift == s)
	        			cont++;	        		  	
	        	}
	        	if(cont < inst->coverage[d][s]){    // verifica se é maior que a corbertura
	        		int custo = inst->coverage[d][s] - cont ;
	        		h2 += custo*custo;   // valor quadratico
	        	}	
        	}
	    }


	    // Restrição H3
	    h3 = 0;
	    for(int n =0; n< inst->nurses; n++){ // percorre cada enfermeiro
	    	for (int d = 0; d < inst-> days -1 ; d++){ // percorre cada dia menos o ultimo 
	    		if(schedule[n][d] == NOITE){        // analise se está no turno da noite
	    			if(schedule[n][d+1] != FOLGA)	// se esta analise se esta em folga no dia seguinte, se não estiver soma 1 ao custo
	    				h3++; 
	    		}
	    	}
	    }



		// Restrição H4 - No mínimo 1 folga não obrigatória a cada 7 dias
        h4 = 0;
        for(int n=0; n< inst->nurses; n++){       // percorre cada enfermeiro  
            for(int d = 0; d < inst->days - 6; d++){ // percorre os dias ate o d-6
                int folgas=0; // armazena qtd de dias com folga 
                for(int x = d; x<d+7; x++){   // percorre a cada sete posições
                    if(schedule[n][x] == FOLGA) {
                    	//Só conta folgas que não são obrigatórias
                    	if (x==0 || (x>0 && schedule[n][x-1]!=NOITE)) {
                    	folgas++;
                  	}
               }
            }
            if(folgas==0) // verifica variavel
            	h4++; // soma        
            }
        }
	   

	    // soma dos problemas
	    problemas = h2+ h3+ h4;

	    //SOMA DE TODOS OS CUSTOS
	    vlr_fitness =  s1*PI + s2*LAMBDA + (h2+ h3+ h4)*THETA; 
        
	}

	//MUTAÇÃO 1
	// void mutacao(double taxa){
	// 	for(int n = 0; n < inst->nurses; n++){
	// 		for(int d = 0; d < inst->days; d++){
	// 			double sorteio = (double)rand() / RAND_MAX; //normaliza o valor para 0-1 (1 = 100%)

	// 			if(sorteio < taxa){
	// 				schedule[n][d] = rand() % inst->shifts; //aplica a mutação aleatoriamente
	// 			}
	// 		}
	// 	}
	// 	fitness();
	// }

	void mutacao(double taxa){
		//verifica se o filho vai sofrer mutação
		double sorteio = (double)rand() / RAND_MAX;

		if (sorteio >= taxa){
			return; //não sofre mutação
		}

		//pega o enfermeiro
		int n = rand() % inst->nurses;
		//pega o dia
		int d = rand() % inst->days;

		//sorteia novo turno != do atual
		int atual = schedule[n][d];
		int novo;
		do{
			novo = rand() % inst->shifts;
		}while(novo == atual);
		
		schedule[n][d] = novo; //aplica a mutação nessa cédula
		fitness(); //calcula novamente o fitness
	}

};

struct Populacao{ //classe população - ponteiro apontando para a instância e um vector para guardar a solução
    vector<Solucao> individuos;
    Instancia* inst;

    Populacao(Instancia* inst, int tamanho){ //construtor da população
        this->inst = inst;
        for (int i=0; i < tamanho; i++){
            individuos.push_back(Solucao(inst));
        }
    }

	int melhorIndice(){ //retorna o índice do melho indivíduo
		int idx = 0;
		for(int i=1; i < individuos.size(); i++){
			if (individuos[i].vlr_fitness < individuos[idx].vlr_fitness){
				idx = i;
			}
		}
		return idx;
	}

	vector<int> melhoresIndices(int k){ //retorna os indíces dos k melhores indivíduos do melhor pro pior
		vector<int> indices;

		for(int i = 0; i < (int)individuos.size(); i++){
			indices.push_back(i); 
		}

		if(k > (int)indices.size()){ //valida pra não pegar mais do que o total
			k = indices.size();
		}

		//colocamos na lista o indice com o menor fitness pro com maior
		partial_sort(indices.begin(), indices.begin() + k, indices.end(), [this](int a, int b){
			return individuos[a].vlr_fitness < individuos[b].vlr_fitness;
		});

		indices.resize(k);
		return indices;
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


    double media(){ //faz o cálculo do valor médio das solucoes da população
        double valor = 0;
        double vlr_media = 0;

        for (int i=0; i<individuos.size(); i++){
            valor += individuos[i].vlr_fitness;
        }
        
        vlr_media = valor / individuos.size();

        return vlr_media;
    }

	int torneio(){ 
		int a = rand() % individuos.size();
		int b = rand() % individuos.size();

		while (a == b){
			b = rand() % individuos.size();
		}

		if(individuos[b].vlr_fitness < individuos[a].vlr_fitness){
			return b;
		}

		if(individuos[b].vlr_fitness > individuos[a].vlr_fitness){
			return a;
		}

		int r = rand() % 2;

		if (r == 0){
			return a;
		}else{
			return b;
		}
	}


	Solucao cruzamento(int pai, int mae){
		Solucao filho = individuos[pai]; //vai começar como uma cópia do pai para evitar fazer todos os cálculos
		
		//int corte = inst->days / 2; //essa forma corta exatamente na metade da escala
		int corte = 1 + rand() % (inst->days - 1); //corte aleatório entre 1 e days-1

		for(int n = 0; n < inst->nurses; n++){ //cada enfermeiro
			for(int d = corte; d < inst->days; d++){ //só os dias depois do corte
				filho.schedule[n][d] = individuos[mae].schedule[n][d];
			}
		}
		filho.fitness();
		return filho;
	}

	vector<Solucao> cruzamento_dois_pontos(int pai, int mae){
		Solucao filho1 = individuos[mae]; //começa como cópia da mãe
		Solucao filho2 = individuos[pai]; //cópia do pai

		//sorteando 2 cortes diferentes entre 1 e days-1
		int corte1 = 1 + rand() % (inst->days - 1);
		int corte2;
		do{
			corte2 = 1 + rand() % (inst->days - 1);
		}while(corte2 == corte1);

		if(corte1 > corte2){ //garante que corte1 < corte2
			int aux = corte1;
			corte1 = corte2;
			corte2 = aux;
		}

		for(int n = 0; n < inst->nurses; n++){
			for(int d = corte1; d < corte2; d++){
				filho1.schedule[n][d] = individuos[pai].schedule[n][d]; //pega os dias do meio do pai
				filho2.schedule[n][d] = individuos[mae].schedule[n][d]; //pega os dias do meio do mae
			}
		}
		filho1.fitness();
		filho2.fitness();

		vector<Solucao> filhos; //guarda os 2 para devolvê-los juntos
		filhos.push_back(filho1);
		filhos.push_back(filho2);
		return filhos;
	}

};


#endif