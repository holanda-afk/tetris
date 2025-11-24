#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define CAPACIDADE_FILA 5
#define CAPACIDADE_PILHA 3

typedef struct {
    char nome; // Tipo da peça
    int id; // ID único da peça
} Peca;

typedef struct {
    Peca fila[CAPACIDADE_FILA];
    int frente;
    int tras;
    int tamanho;
} FilaCircular;

typedef struct {
    Peca pilha[CAPACIDADE_PILHA];
    int topo;
} Pilha;

// Função para gerar uma nova peça
Peca gerarPeca(int id) {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca novaPeca;
    novaPeca.nome = tipos[rand() % 4];
    novaPeca.id = id;
    return novaPeca;
}

// Função para inicializar a fila
void inicializarFila(FilaCircular* fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
}

// Função para inicializar a pilha
void inicializarPilha(Pilha* pilha) {
    pilha->topo = -1;
}

// Função para verificar se a fila está cheia
bool filaCheia(FilaCircular* fila) {
    return fila->tamanho == CAPACIDADE_FILA;
}

// Função para verificar se a pilha está cheia
bool pilhaCheia(Pilha* pilha) {
    return pilha->topo == CAPACIDADE_PILHA - 1;
}

// Função para inserir peça na fila
void enfileirar(FilaCircular* fila, Peca peca) {
    if (!filaCheia(fila)) {
        fila->tras = (fila->tras + 1) % CAPACIDADE_FILA;
        fila->fila[fila->tras] = peca;
        fila->tamanho++;
    }
}

// Função para remover peça da fila
Peca desenfileirar(FilaCircular* fila) {
    Peca peca = {0, 0};
    if (fila->tamanho > 0) {
        peca = fila->fila[fila->frente];
        fila->frente = (fila->frente + 1) % CAPACIDADE_FILA;
        fila->tamanho--;
    }
    return peca;
}

// Função para adicionar peça à pilha
void empilhar(Pilha* pilha, Peca peca) {
    if (!pilhaCheia(pilha)) {
        pilha->topo++;
        pilha->pilha[pilha->topo] = peca;
    }
}

// Função para remover peça da pilha
Peca desempilhar(Pilha* pilha) {
    Peca peca = {0, 0};
    if (pilha->topo >= 0) {
        peca = pilha->pilha[pilha->topo];
        pilha->topo--;
    }
    return peca;
}

// Função para trocar a peça da fila com a da pilha
void trocarPeca(FilaCircular* fila, Pilha* pilha) {
    if (fila->tamanho > 0 && pilha->topo >= 0) {
        Peca pecaFila = fila->fila[fila->frente];
        Peca pecaPilha = pilha->pilha[pilha->topo];

        fila->fila[fila->frente] = pecaPilha;
        pilha->pilha[pilha->topo] = pecaFila;
    }
}

// Função para trocar as três primeiras da fila com as três da pilha
void trocaMultipla(FilaCircular* fila, Pilha* pilha) {
    if (fila->tamanho >= 3 && pilha->topo >= 2) {
        for (int i = 0; i < 3; i++) {
            Peca pecaFila = fila->fila[(fila->frente + i) % CAPACIDADE_FILA];
            Peca pecaPilha = pilha->pilha[pilha->topo - i];

            fila->fila[(fila->frente + i) % CAPACIDADE_FILA] = pecaPilha;
            pilha->pilha[pilha->topo - i] = pecaFila;
        }
    }
}

// Função para exibir o estado atual da fila e da pilha
void exibirEstado(FilaCircular

