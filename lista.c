
/*
- Inicializa
- Finalizar
- Vazia
- Cheia
- Existe
- RemoverOrdenado
- ObterQtd
- ObterValor
- InserirOrdenado
--------------
- RemoverNoInicio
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

int obterQtd(TLista lista) {
    return lista.qtd;
}

double obterValor(TLista lista, int i) {
    TNo *aux = lista.primeiro;

    for(int j = 0; j < i; j++)
        aux = aux->prox;
    
    return aux->info;
}

void inserirOrdenado(TLista *lista, double num) {
    if (cheia()){
        printf("\nSem espaço na memória\n");
        return;
    }

    if (existe(*lista, num)){
        printf("\nNão aceitamos número duplicado\n");
        return;
    }

    TNo *novo = (TNo*)malloc(sizeof(TNo));
    novo->info = num;

    TNo *anterior = NULL;
    TNo *atual = lista->primeiro;

    while (atual != NULL && atual->info < num) {
        anterior = atual;
        atual = atual->prox;
    }
    
    novo->prox = atual;

    if(anterior == NULL)
        lista->primeiro = novo;
    else 
        anterior->prox = novo;
    
    lista->qtd++;
}

void removerNoInicio(TLista *lista) {
    TNo *aux = lista->primeiro;
    lista->primeiro = lista->primeiro->prox;
    free(aux);
    lista->qtd--;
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