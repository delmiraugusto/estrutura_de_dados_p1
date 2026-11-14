
/*
- Inicializa
- Finalizar
--------------
- Vazia
- Cheia
- InserirOrdenado
- RemoverOrdenado
- RemoverNoInicio
- Existe
- ObterQtd
- ObterValor
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct TNo
{
  double info;
  struct TNo *prox;
} TNo;

typedef struct TLista
{
  int qtd;
  TNo *primeiro;
} TLista;

void inicializar(TLista *lista) {
    lista->qtd = 0;
    lista->primeiro = NULL;
}

void finalizar(TLista *lista){
  while (lista->primeiro != NULL) {
    TNo *aux = lista->primeiro;
    lista->primeiro = lista->primeiro->prox;
    free(aux);
  }

  lista->qtd = 0;
}

bool vazia(TLista lista) {
    return (lista.qtd == 0 && lista.primeiro == NULL);
}

// bool cheia(TLista *lista) {
//     TNo *aux = (TNo*)malloc(sizeof(TNo));
//     if(aux == )
// }


int main(void)
{
   TLista lista;
   int i,n;
   double num;

   inicializar(&lista);        

   scanf("%i",&n);
   for (i=0;i<n;i++)
   {
       scanf("%lf", &num);
       inserirOrdenado(&lista, num);      
   }           

   for (i=0;i<obterQtd(lista);i++)
   {
       printf("%.1lf ",obterValor(lista, i));      
   }           
   printf("\n");

   scanf("%i",&n);       
   for (i=0;i<n;i++)
   {
    scanf("%lf", &num);
        if (existe(lista,num))
        {
           removerOrdenado(&lista, num);      
           printf("%.2lf existe e foi removido!\n", num);
        }
        else
           printf("%.2lf nao encontrado!\n", num);
   }           

   while(!vazia(lista))
   {
       printf("%.1lf ",obterValor(lista,0));      
       removerNoInicio(&lista);
   }           
   printf("\n");

   finalizar(&lista);
   return 0;
}