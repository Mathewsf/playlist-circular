#ifndef NODE_H
#define NODE_H

#include <stdlib.h>
#include "globals.h"

typedef struct {
    int codigo;
    char titulo[TAM_TEXTO];
    char artista[TAM_TEXTO];
} Musica;

typedef struct node {
    Musica dado;
    struct node *next;
    struct node *prev;
} Node;

static Node *createNode(const Musica *item, Node *next, Node *prev) {
    Node *newNode = malloc(sizeof(Node));
    if (newNode != NULL) {
        newNode->dado = *item;
        newNode->next = next;
        newNode->prev = prev;
    }

    return newNode;
}

#endif
