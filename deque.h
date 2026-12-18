#ifndef DEQUE_H
#define DEQUE_H

#include <stdbool.h>
#include "node.h"

typedef struct {
    Node *front;
    Node *back;
    int tamanho;
} Deque;

typedef enum {
    COMECO,
    FIM
} Extremidade;

static void initDeque(Deque *ptr) {
    ptr->front = NULL;
    ptr->back = NULL;
    ptr->tamanho = 0;
}

static bool isEmpty(const Deque *ptr) {
    return ptr->front == NULL;
}

static bool enqueue(Deque *ptr, const Musica *item, Extremidade lado) {
    Node *newNode = createNode(item, NULL, NULL);
    if (newNode == NULL) {
        return false;
    }

    if (isEmpty(ptr)) {
        ptr->front = newNode;
        ptr->back = newNode;
    } else if (lado == COMECO) {
        newNode->next = ptr->front;
        ptr->front->prev = newNode;
        ptr->front = newNode;
    } else {
        newNode->prev = ptr->back;
        ptr->back->next = newNode;
        ptr->back = newNode;
    }

    ptr->tamanho++;
    return true;
}

static void dequeue(Deque *ptr, Extremidade lado) {
    if (isEmpty(ptr)) {
        return;
    }

    Node *aux = lado == COMECO ? ptr->front : ptr->back;
    if (aux->prev == NULL) {
        ptr->front = aux->next;
    } else {
        aux->prev->next = aux->next;
    }
    if (aux->next == NULL) {
        ptr->back = aux->prev;
    } else {
        aux->next->prev = aux->prev;
    }

    free(aux);
    ptr->tamanho--;
}

static bool registrarReproducao(Deque *ptr, const Musica *item) {
    // O histórico guarda uma cópia da música em um nó próprio.
    if (!enqueue(ptr, item, COMECO)) {
        return false;
    }

    if (ptr->tamanho > LIMITE_HISTORICO) {
        dequeue(ptr, FIM);
    }

    return true;
}

static void destroyDeque(Deque *ptr) {
    while (!isEmpty(ptr)) {
        dequeue(ptr, COMECO);
    }
}

#endif
