#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <limits.h>
#include <stdbool.h>
#include "node.h"

typedef struct {
    Node *primeiro;
    Node *ultimo;
    Node *atual;
    int tamanho;
    int ultimoCodigo;
} Playlist;

static void initPlaylist(Playlist *ptr) {
    ptr->primeiro = NULL;
    ptr->ultimo = NULL;
    ptr->atual = NULL;
    ptr->tamanho = 0;
    ptr->ultimoCodigo = 0;
}

static bool inserirMusica(Playlist *ptr, const Musica *item) {
    if (ptr->ultimoCodigo == INT_MAX) {
        return false;
    }

    Node *newNode = createNode(item, ptr->primeiro, ptr->ultimo);
    if (newNode == NULL) {
        return false;
    }

    if (ptr->primeiro == NULL) {
        newNode->prev = newNode;
        newNode->next = newNode;
        ptr->primeiro = newNode;
        ptr->atual = newNode;
    } else {
        // Fecha o círculo nos dois sentidos a cada inserção.
        ptr->ultimo->next = newNode;
        ptr->primeiro->prev = newNode;
    }

    ptr->ultimo = newNode;
    newNode->dado.codigo = ++ptr->ultimoCodigo;
    ptr->tamanho++;
    return true;
}

static Node *buscarMusica(const Playlist *ptr, int codigo) {
    Node *aux = ptr->primeiro;
    if (aux == NULL) {
        return NULL;
    }

    do {
        if (aux->dado.codigo == codigo) {
            return aux;
        }
        aux = aux->next;
    } while (aux != ptr->primeiro);

    return NULL;
}

static void removerNo(Playlist *ptr, Node *aux) {
    if (ptr->primeiro == ptr->ultimo) {
        ptr->primeiro = NULL;
        ptr->ultimo = NULL;
        ptr->atual = NULL;
    } else {
        aux->prev->next = aux->next;
        aux->next->prev = aux->prev;

        if (aux == ptr->primeiro) {
            ptr->primeiro = aux->next;
        }
        if (aux == ptr->ultimo) {
            ptr->ultimo = aux->prev;
        }
        if (aux == ptr->atual) {
            ptr->atual = aux->next;
        }
    }

    free(aux);
    ptr->tamanho--;
}

static bool removerMusica(Playlist *ptr, int codigo) {
    Node *aux = buscarMusica(ptr, codigo);
    if (aux == NULL) {
        return false;
    }

    removerNo(ptr, aux);
    return true;
}

static void destroyPlaylist(Playlist *ptr) {
    while (ptr->primeiro != NULL) {
        removerNo(ptr, ptr->primeiro);
    }
}

#endif
