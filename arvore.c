#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura da sala da mansão
typedef struct Sala {
    char nome[50];
    struct Sala* esq;
    struct Sala* dir;
} Sala;

// Função: cria uma nova sala dinamicamente
Sala* criarSala(const char* nome) {
    Sala* nova = (Sala*) malloc(sizeof(Sala));
    strcpy(nova->nome, nome);
    nova->esq = NULL;
    nova->dir = NULL;
    return nova;
}

// Função: permite ao jogador explorar a mansão
void explorarSalas(Sala* atual) {
    char opcao;

    while (atual != NULL) {
        printf("\nVocê está na sala: %s\n", atual->nome);

        // Se for folha, terminou a exploração
        if (atual->esq == NULL && atual->dir == NULL) {
            printf("Não há mais caminhos. Fim da exploração!\n");
            return;
        }

        printf("Escolha para onde ir:\n");
        if (atual->esq != NULL) printf("(e) Ir para a esquerda (%s)\n", atual->esq->nome);
        if (atual->dir != NULL) printf("(d) Ir para a direita (%s)\n", atual->dir->nome);
        printf("(s) Sair\n> ");

        scanf(" %c", &opcao);

        if (opcao == 'e' && atual->esq != NULL) {
            atual = atual->esq;
        } 
        else if (opcao == 'd' && atual->dir != NULL) {
            atual = atual->dir;
        }
        else if (opcao == 's') {
            printf("Exploração encerrada.\n");
            return;
        }
        else {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

int main() {
    // Montando a mansão (árvore binária fixa)
    Sala* hall = criarSala("Hall de Entrada");

    hall->esq = criarSala("Sala de Estar");
    hall->dir = criarSala("Cozinha");

    hall->esq->esq = criarSala("Biblioteca");
    hall->esq->dir = criarSala("Jardim");

    hall->dir->esq = criarSala("Despensa");
    hall->dir->dir = criarSala("Sala de Jantar");

    printf("Bem-vindo ao Detective Quest!\n");
    explorarSalas(hall);

    return 0;
}
