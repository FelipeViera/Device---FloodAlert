#include <stdio.h>
#include <stdlib.h> 

/*
Autor: Felipe Vieira da Silva
Data: 27-11-2026
Descrição: Algoritmo simples em C para testar a função de mediana com alocação dinâmica de memória.
Detalhe: Não foi feito o cálculo final da mediana (pegar o valor do centro do conjunto) -> Parte mais trivial.


*/


    void Median(int size){


        //Alocação dinâmica com base no tamanho do vetor.
        int *p = (int*)malloc(size*sizeof(int));


        //Substituir este trecho por uma função que realiza a leitura do sensor ultrassônico
        *p = 9;
        *(p+1) = 12;
        *(p+2) = 2;
        *(p+3) = 7;
        *(p+4) = 39; 
        //
        

        //Ponteiro auxiliar com o conjunto de dados ordenado.
        int *aux_p = (int*)malloc(size*sizeof(int));
        

        int i = 0;
        int j = 0;

        //Ordena de forma crescente o conjunto de dados com base na quantidade de números maiores
        for (i = 0; i < 5; i++) {

            int count = -1; 
            int n_copys = -1;
            for ( j = 0; j < 5; j++){

                printf("%d vs %d \n", *(p+i), *(p+j));
                if (*(p+i) >= *(p+j)){
                
                    count++;
                    if (*(p+i) == *(p+j)){
                        n_copys++;
                    }

                }

            }
            printf("COUNT = %d\n", count);


        *(aux_p+count) = *(p+i);

            if (n_copys > 0){
                printf("rotina de n_copys\n");
                for (int z = 0; z <= n_copys; z++){
            
                    *(aux_p + (count-z)) = *(p+i);
                }
            }

        }

        for (i = 0; i < 5; i++ ){

            printf("%d\n", aux_p[i]);

        }

        free(p);
        p = NULL;
        free(aux_p);
        aux_p = NULL;




    }



int main(void) {


    Median(5);
    

    return 0;
}