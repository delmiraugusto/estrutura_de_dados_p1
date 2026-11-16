#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct TNo {
    char info;
    struct TNo *prox;
} TNo;

typedef struct TFila{
    TNo *primeiro;
    TNo *ultimo;
} TFila;

void inicializar(TFila *fila) {
    fila->primeiro = NULL;
    fila->ultimo = NULL;
}

void finalizar(TFila *fila) {
  while (fila->primeiro != NULL) {
    TNo *aux = fila->primeiro;
    fila->primeiro = fila->primeiro->prox;
    free(aux);
  }
  fila->ultimo = NULL;
}

bool vazia(TFila fila) {
    return (fila.primeiro == NULL);
}

bool cheia() {
    TNo *aux = (TNo*)malloc(sizeof(TNo));

    if (aux == NULL)
        return true;
    
    free(aux);

    return false; 
}

void inserir(TFila *fila, char info) {
    if(cheia()) {
        printf("\nSem espaço na memória, compre RAM.\n");
        return;
    }

    TNo *no = (TNo*)malloc(sizeof(TNo)); 
    no->info = info;
    no->prox = NULL;

    if (fila->primeiro == NULL)
        fila->primeiro = no;
    else
        fila->ultimo->prox = no;

    fila->ultimo = no;
}

void remover(TFila *fila) {
    if(vazia(*fila)) {
        printf("\nFila vazia, não há o que remover.\n");
        return;
    }

    TNo *aux = fila->primeiro;
    fila->primeiro = fila->primeiro->prox;

    if(fila->primeiro == NULL)
        fila->ultimo = NULL;

    free(aux);
}

char primeiro (TFila fila) {
    return fila.primeiro->info;
}

int main(void)
{
   TFila fila;
   char texto[100];
   int i,n;

   inicializar(&fila);        
   
   printf("Entre com a expressao:");
   scanf("%[^\n]s", texto);

   n = strlen(texto);
   for(i=0;i<n;i++)
     if (  texto[i] == '(' || texto[i] == ')' || 
           texto[i] == '{' || texto[i] == '}' || 
           texto[i] == '[' || texto[i] == ']')
       inserir(&fila, texto[i]);

   printf("foram encontrados os seguintes agrupadores: ");     
   while (!vazia(fila))
   {
      printf("%c", primeiro(fila));
      remover(&fila);
   }

   printf("\n");

   finalizar(&fila);
   return 0;
}