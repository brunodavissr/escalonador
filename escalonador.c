#include <stdlib.h>

typedef struct pcb {
    unsigned int fila;
    unsigned int id;
    struct pcb *proximo;
    struct pcb *anterior;
}PCB;

typedef struct {
    unsigned int tamanho;
    PCB *inicio;
    PCB *fim;
} Fila;

void inicializar_fila(Fila *fila) {
    fila->tamanho = 0;
    fila->inicio = NULL;
    fila->fim = NULL;
}

// void inserir_na_fila(Fila *fila) {

// }

// int randomizar(int limite) {

// }

int main(void) {
    Fila escalonador[32];

    for(int i = 0; i < 32; i++) {
        inicializar_fila(&(escalonador[i]));
    }

    return 0;
}
