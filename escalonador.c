#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct pcb {
    unsigned int fila;
    unsigned int id;
    struct pcb *proximo;
    struct pcb *anterior;
} PCB;

typedef struct {
    unsigned int tamanho;
    PCB *inicio;
    PCB *fim;
} Fila;

Fila escalonador[32];

// Inicializa uma fila vazia
void inicializar_fila(Fila *fila) {
    fila->tamanho = 0;
    fila->inicio = NULL;
    fila->fim = NULL;
}

// Insere um PCB no final da fila correspondente
void inserir_na_fila(Fila *fila, PCB *pcb) {
    pcb->proximo = NULL;
    pcb->anterior = fila->fim;

    if (fila->fim)
        fila->fim->proximo = pcb;
    else
        fila->inicio = pcb;

    fila->fim = pcb;
    fila->tamanho++;
}

// Remove um PCB da fila
void remover_da_fila(Fila *fila, PCB *pcb) {
    if (pcb->anterior)
        pcb->anterior->proximo = pcb->proximo;
    else
        fila->inicio = pcb->proximo;

    if (pcb->proximo)
        pcb->proximo->anterior = pcb->anterior;
    else
        fila->fim = pcb->anterior;

    fila->tamanho--;
}

// Cria um novo PCB
PCB *criar_pcb(unsigned int id, unsigned int fila) {
    PCB *novo = malloc(sizeof(PCB));
    novo->id = id;
    novo->fila = fila;
    novo->proximo = NULL;
    novo->anterior = NULL;
    return novo;
}

// Promove o processo do início da fila
void promover_processo(unsigned int fila_origem) {
    if (escalonador[fila_origem].tamanho == 0) return;

    PCB *pcb = escalonador[fila_origem].inicio;

    remover_da_fila(&escalonador[fila_origem], pcb);

    if (fila_origem == 0) {
        printf("Executando processo ID=%u (fila 0)\n", pcb->id);
        free(pcb);
    } else {
        pcb->fila = fila_origem - 1;
        inserir_na_fila(&escalonador[fila_origem - 1], pcb);
        printf("Promovido processo ID=%u da fila %u para %u\n", pcb->id, fila_origem, fila_origem - 1);
    }
}

int main(void) {
    srand(time(NULL));

    // Inicializa todas as filas
    for (int i = 0; i < 32; i++) {
        inicializar_fila(&(escalonador[i]));
    }

    int quantidade_processos_criados = 0;
    PCB *ultimo_criado = NULL;

    for (int i = 0; i < 1000000; i++) {
        int fila_novo_processo = rand() % 32;
        int id_processo = rand() % 1000000;

        PCB *novo = criar_pcb(id_processo, fila_novo_processo);
        inserir_na_fila(&escalonador[fila_novo_processo], novo);
        ultimo_criado = novo;

        quantidade_processos_criados++;

        printf("Criado processo ID=%d na fila %d\n", id_processo, fila_novo_processo);

        if (quantidade_processos_criados == 10) {
            promover_processo(ultimo_criado->fila);
            quantidade_processos_criados = 0;
        }
    }

    return 0;
}
