
/*
- Inicializa
- Finalizar
- Vazia
- Cheia
- Existe
- RemoverOrdenado
--------------
- InserirOrdenado
- RemoverNoInicio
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

bool cheia() {
    TNo *aux = (TNo*)malloc(sizeof(TNo));
    if(aux == NULL)
        return true;

    free(aux);
    return false;
}

bool existe(TLista lista, double num) {
    while (lista.primeiro != NULL){
        if (lista.primeiro->info == num)
            return true;
        else
            lista.primeiro = lista.primeiro->prox;
    }

    return false;
}

void removerOrdenado(TLista *lista, double info) {
    TNo *atual = lista->primeiro;
    TNo *anterior = lista->primeiro;

    if(atual->info == info) {
        lista->primeiro = lista->primeiro->prox;
        free(atual);
        lista->qtd--;
        return;
    }

    while(atual->prox != NULL) {
        anterior = atual;
        atual = atual->prox;
        
        if(atual->info == info) {
            anterior->prox = atual->prox;
            free(atual);
            lista->qtd--;

            return;
        }
    }
}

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