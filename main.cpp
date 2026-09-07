#include <iostream>
#include "instancia.h"
#include "solucao.h"
#include "Crono.h"
#include "populacao.h"

#define tamanho_populacao 1000

int main(int argc, char** argv){
    unsigned int seed = Crono::getRandom();
    printf("seed usada: %u\n", seed);
    srand(seed);

    string arquivo = "instancias/25.nsp";

    Instancia inst;
    inst.ler(arquivo);
    Populacao pop(&inst, tamanho_populacao);

    printf("tamanho populacao: %d\n", (int)pop.individuos.size());
    for (int i=0; i<pop.individuos.size(); i++){
        printf("individuo %d - fitness: %f\n", i, pop.individuos[i].vlr_fitness);
    }

    printf("melhor: %f\n", pop.melhor());
    printf("pior: %f\n", pop.pior());
    printf("media: %f\n", pop.media());

    //printf("nurses=%d days=%d shifts=%d\n", inst.nurses, inst.days, inst.shifts);

    //imprime e a matriz coverage inteira
    // for (int d=0; d<inst.days; d++){
    //     for (int s=0; s<inst.shifts; s++){
    //         printf("%d ", inst.coverage[d][s]);
    //     }
    //     printf("\n");
    // }

    //imprime a matriz de preferences
    // for (int n=0; n<inst.nurses; n++){
    //     printf("enfermeiro %d:\n", n);
    //     for (int d=0; d<inst.days; d++){
    //         for (int s=0; s<inst.shifts; s++){
    //             printf("%d ", inst.preference[n][d][s]);
    //         }
    //         printf("\n");
    //     }
    // }

    return 0;
}