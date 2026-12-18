/*
 * No terminal integrado do Windows, execute uma linha por vez.
 *
 *    gcc -std=c11 -Wall -Wextra -pedantic main.c -o playlist.exe
 * 
 *    .\playlist.exe
 *
 * A primeira linha compila o projeto e a segunda abre o menu.
 * Digite o número da opção desejada e pressione Enter.
 */

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "playlist.h"
#include "deque.h"

static bool lerTexto(const char *mensagem, char *texto, int capacidade) {
    for (;;) {
        printf("%s", mensagem);
        fflush(stdout);

        if (fgets(texto, capacidade, stdin) == NULL) {
            return false;
        }

        char *quebra = strchr(texto, '\n');
        if (quebra != NULL) {
            *quebra = '\0';
        } else {
            int caractere = getchar();
            if (caractere != '\n' && caractere != EOF) {
                do {
                    caractere = getchar();
                } while (caractere != '\n' && caractere != EOF);

                printf("Digite ate %d caracteres.\n", capacidade - 1);
                continue;
            }
        }

        char *inicio = texto;
        char *fim = texto + strlen(texto);
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }
        while (fim > inicio && isspace((unsigned char)fim[-1])) {
            fim--;
        }

        if (fim > inicio) {
            size_t tamanho = (size_t)(fim - inicio);
            memmove(texto, inicio, tamanho);
            texto[tamanho] = '\0';
            return true;
        }

        puts("O campo precisa ser preenchido.");
    }
}

static bool lerNumero(const char *mensagem, int *numero) {
    char texto[32];

    while (lerTexto(mensagem, texto, sizeof(texto))) {
        char *fim;
        errno = 0;
        long valor = strtol(texto, &fim, 10);

        if (fim != texto && *fim == '\0' && errno == 0 &&
            valor >= 0 && valor <= INT_MAX) {
            *numero = (int)valor;
            return true;
        }

        puts("Digite um numero inteiro nao negativo.");
    }

    return false;
}

static bool carregarExemplos(Playlist *ptr) {
    const Musica musicas[] = {
        {.titulo = "Tempo Perdido", .artista = "Legiao Urbana"},
        {.titulo = "Lanterna dos Afogados", .artista = "Os Paralamas do Sucesso"},
        {.titulo = "O Segundo Sol", .artista = "Cassia Eller"},
        {.titulo = "Por Onde Andei", .artista = "Nando Reis"},
        {.titulo = "Anna Julia", .artista = "Los Hermanos"},
        {.titulo = "Ainda E Cedo", .artista = "Legiao Urbana"}
    };

    for (size_t i = 0; i < sizeof(musicas) / sizeof(musicas[0]); i++) {
        if (!inserirMusica(ptr, &musicas[i])) {
            return false;
        }
    }

    return true;
}

static void imprimirMusica(const Musica *musica) {
    printf("#%d | %s - %s\n", musica->codigo, musica->titulo, musica->artista);
}

static void imprimirMenu(const Playlist *playlist, const Deque *historico) {
    puts("\n----------------------------------------------------------");
    printf(" PLAYLIST CIRCULAR  |  Faixas: %d  |  Historico: %d/%d\n",
           playlist->tamanho, historico->tamanho, LIMITE_HISTORICO);
    puts("----------------------------------------------------------");

    printf(" Selecionada: ");
    if (playlist->atual == NULL) {
        puts("(playlist vazia)");
    } else {
        imprimirMusica(&playlist->atual->dado);
    }

    puts("\n [1] Tocar selecionada       [5] Ver historico");
    puts(" [2] Proxima faixa            [6] Adicionar musica");
    puts(" [3] Faixa anterior           [7] Buscar pelo titulo");
    puts(" [4] Ver playlist             [8] Remover pelo codigo");
    puts(" [0] Sair");
    puts("----------------------------------------------------------");
}

static void imprimirPlaylist(const Playlist *ptr, const char *trecho) {
    if (ptr->primeiro == NULL) {
        puts("A playlist esta vazia.");
        return;
    }

    bool encontrou = false;
    const Node *aux = ptr->primeiro;
    do {
        if (strstr(aux->dado.titulo, trecho) != NULL) {
            printf(" %c ", aux == ptr->atual ? '>' : ' ');
            imprimirMusica(&aux->dado);
            encontrou = true;
        }
        aux = aux->next;
    } while (aux != ptr->primeiro);

    if (!encontrou) {
        puts("Nenhuma musica encontrada.");
    }
}

static void imprimirHistorico(const Deque *ptr) {
    puts("\n HISTORICO | Da reproducao mais recente para a mais antiga");
    if (isEmpty(ptr)) {
        puts("Nenhuma musica tocada.");
        return;
    }

    int posicao = 1;
    for (const Node *aux = ptr->front; aux != NULL; aux = aux->next) {
        printf(" %d. ", posicao++);
        imprimirMusica(&aux->dado);
    }
}

static void tocarMusica(Playlist *playlist, Deque *historico, Node *musica) {
    if (musica == NULL) {
        puts("A playlist esta vazia.");
        return;
    }
    if (!registrarReproducao(historico, &musica->dado)) {
        puts("Memoria insuficiente para registrar a reproducao.");
        return;
    }

    playlist->atual = musica;
    printf("Tocando: ");
    imprimirMusica(&musica->dado);
}

static void adicionarMusica(Playlist *ptr) {
    Musica musica = {0};

    if (!lerTexto("Titulo: ", musica.titulo, sizeof(musica.titulo)) ||
        !lerTexto("Artista: ", musica.artista, sizeof(musica.artista))) {
        return;
    }

    if (inserirMusica(ptr, &musica)) {
        printf("Musica adicionada: ");
        imprimirMusica(&ptr->ultimo->dado);
    } else {
        puts("Nao foi possivel adicionar a musica.");
    }
}

int main(void) {
    Playlist playlist;
    Deque historico;
    int opcao;

    initPlaylist(&playlist);
    initDeque(&historico);

    if (!carregarExemplos(&playlist)) {
        fputs("Nao foi possivel carregar as musicas de exemplo.\n", stderr);
        destroyPlaylist(&playlist);
        return EXIT_FAILURE;
    }

    do {
        imprimirMenu(&playlist, &historico);
        if (!lerNumero("Escolha uma opcao: ", &opcao)) {
            break;
        }

        switch (opcao) {
            case 0:
                break;
            case 1:
                tocarMusica(&playlist, &historico, playlist.atual);
                break;
            case 2:
                tocarMusica(&playlist, &historico,
                            playlist.atual == NULL ? NULL : playlist.atual->next);
                break;
            case 3:
                tocarMusica(&playlist, &historico,
                            playlist.atual == NULL ? NULL : playlist.atual->prev);
                break;
            case 4:
                puts("\n FAIXAS DA PLAYLIST | > indica a selecionada");
                imprimirPlaylist(&playlist, "");
                break;
            case 5:
                imprimirHistorico(&historico);
                break;
            case 6:
                adicionarMusica(&playlist);
                break;
            case 7: {
                char trecho[TAM_TEXTO];
                if (lerTexto("Parte do titulo (respeite maiusculas e minusculas): ",
                             trecho, sizeof(trecho))) {
                    imprimirPlaylist(&playlist, trecho);
                }
                break;
            }
            case 8: {
                int codigo;
                if (lerNumero("Codigo da musica (sem o #): ", &codigo)) {
                    if (removerMusica(&playlist, codigo)) {
                        printf("Musica #%d removida.\n", codigo);
                    } else {
                        puts("Codigo nao encontrado na playlist.");
                    }
                }
                break;
            }
            default:
                puts("Opcao invalida.");
        }
    } while (opcao != 0 && !feof(stdin) && !ferror(stdin));

    destroyPlaylist(&playlist);
    destroyDeque(&historico);
    puts("Playlist encerrada.");
    return EXIT_SUCCESS;
}
