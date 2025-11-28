//#include <stdio.h>

// Desafio Tetris Stack
// Tema 3 - Integração de Fila e Pilha
// Este código inicial serve como base para o desenvolvimento do sistema de controle de peças.
// Use as instruções de cada nível para desenvolver o desafio.

//int main() {

    // 🧩 Nível Novato: Fila de Peças Futuras
    //
    // - Crie uma struct Peca com os campos: tipo (char) e id (int).
    // - Implemente uma fila circular com capacidade para 5 peças.
    // - Crie funções como inicializarFila(), enqueue(), dequeue(), filaCheia(), filaVazia().
    // - Cada peça deve ser gerada automaticamente com um tipo aleatório e id sequencial.
    // - Exiba a fila após cada ação com uma função mostrarFila().
    // - Use um menu com opções como:
    //      1 - Jogar peça (remover da frente)
    //      0 - Sair
    // - A cada remoção, insira uma nova peça ao final da fila.



    // 🧠 Nível Aventureiro: Adição da Pilha de Reserva
    //
    // - Implemente uma pilha linear com capacidade para 3 peças.
    // - Crie funções como inicializarPilha(), push(), pop(), pilhaCheia(), pilhaVazia().
    // - Permita enviar uma peça da fila para a pilha (reserva).
    // - Crie um menu com opção:
    //      2 - Enviar peça da fila para a reserva (pilha)
    //      3 - Usar peça da reserva (remover do topo da pilha)
    // - Exiba a pilha junto com a fila após cada ação com mostrarPilha().
    // - Mantenha a fila sempre com 5 peças (repondo com gerarPeca()).


    // 🔄 Nível Mestre: Integração Estratégica entre Fila e Pilha
    //
    // - Implemente interações avançadas entre as estruturas:
    //      4 - Trocar a peça da frente da fila com o topo da pilha
    //      5 - Trocar os 3 primeiros da fila com as 3 peças da pilha
    // - Para a opção 4:
    //      Verifique se a fila não está vazia e a pilha tem ao menos 1 peça.
    //      Troque os elementos diretamente nos arrays.
    // - Para a opção 5:
    //      Verifique se a pilha tem exatamente 3 peças e a fila ao menos 3.
    //      Use a lógica de índice circular para acessar os primeiros da fila.
    // - Sempre valide as condições antes da troca e informe mensagens claras ao usuário.
    // - Use funções auxiliares, se quiser, para modularizar a lógica de troca.
    // - O menu deve ficar assim:
    //      4 - Trocar peça da frente com topo da pilha
    //      5 - Trocar 3 primeiros da fila com os 3 da pilha


  //  return 0;
//}
// ============================================================================
// PROJETO: CÓDIGO DA ILHA - EDIÇÃO TETRIS-STACK MESTRE
// Autor: Fabrício Vieira de Souza
// Data: 27/11/2025
// Objetivo: Gerenciador de peças com fila circular e pilha de reserva, 
// permitindo ações estratégicas como jogar, reservar, usar, e trocas.
// https://github.com/EstruturaDados/tetris-guitfab
// ============================================================================

#include <stdio.h>
#include <stdlib.h>

#define TAM_FILA 5
#define TAM_PILHA 3

// Struct que representa uma peça do Tetris
typedef struct {
    char nome; // Tipo da peça: 'I', 'O', 'T', 'L'
    int id;    // Identificador único da peça
} Peca;

// Fila circular
typedef struct {
    Peca itens[TAM_FILA];
    int inicio;
    int total;
} Fila;

// Pilha linear
typedef struct {
    Peca itens[TAM_PILHA];
    int topo;
} Pilha;

// Inicializa a fila
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->total = 0;
}

// Inicializa a pilha
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// Verifica se a fila está vazia
int filaVazia(Fila *f) {
    return f->total == 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *f) {
    return f->total == TAM_FILA;
}

// Verifica se a pilha está vazia
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

// Verifica se a pilha está cheia
int pilhaCheia(Pilha *p) {
    return p->topo == TAM_PILHA - 1;
}

// Insere peça no final da fila
void inserirFila(Fila *f, Peca p) {
    if (filaCheia(f)) return;
    int fim = (f->inicio + f->total) % TAM_FILA;
    f->itens[fim] = p;
    f->total++;
}

// Remove peça da frente da fila
Peca removerFila(Fila *f) {
    Peca p = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->total--;
    return p;
}

// Insere peça no topo da pilha
void pushPilha(Pilha *p, Peca pe) {
    if (!pilhaCheia(p)) {
        p->topo++;
        p->itens[p->topo] = pe;
    }
}

// Remove peça do topo da pilha
Peca popPilha(Pilha *p) {
    return p->itens[p->topo--];
}

// Gera uma nova peça automaticamente
Peca gerarPeca(int idAtual) {
    Peca p;
    char tipos[4] = {'I', 'O', 'T', 'L'};
    p.nome = tipos[idAtual % 4];
    p.id = idAtual;
    return p;
}

// Mostra o estado atual da fila
void mostrarFila(Fila f) {
    printf("Fila de peças: ");
    for (int i = 0; i < f.total; i++) {
        int idx = (f.inicio + i) % TAM_FILA;
        printf("[%c %d] ", f.itens[idx].nome, f.itens[idx].id);
    }
    printf("\n");
}

// Mostra o estado atual da pilha
void mostrarPilha(Pilha p) {
    printf("Pilha de reserva (Topo -> Base): ");
    if (pilhaVazia(&p)) {
        printf("\n");
        return;
    }
    for (int i = p.topo; i >= 0; i--) {
        printf("[%c %d] ", p.itens[i].nome, p.itens[i].id);
    }
    printf("\n");
}

// Troca simples: frente da fila <-> topo da pilha
int trocarTopoFilaPilha(Fila *f, Pilha *p) {
    if (filaVazia(f) || pilhaVazia(p)) return 0;
    Peca temp = f->itens[f->inicio];
    f->itens[f->inicio] = p->itens[p->topo];
    p->itens[p->topo] = temp;
    return 1;
}

// Troca múltipla: 3 primeiros da fila <-> 3 da pilha
int trocarTresFilaPilha(Fila *f, Pilha *p) {
    if (f->total < 3 || p->topo + 1 < 3) return 0;
    for (int i = 0; i < 3; i++) {
        int idxFila = (f->inicio + i) % TAM_FILA;
        Peca temp = f->itens[idxFila];
        f->itens[idxFila] = p->itens[p->topo - i];
        p->itens[p->topo - i] = temp;
    }
    return 1;
}

int main() {
    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    int geradorID = 0; // contador para IDs
    int opcao;

    // Pré-carregar fila com 5 peças
    for (int i = 0; i < TAM_FILA; i++) {
        inserirFila(&fila, gerarPeca(geradorID++));
    }

    do {
        mostrarFila(fila);
        mostrarPilha(pilha);

        printf("\n--- MENU ---\n");
        printf("1 - Jogar peça da frente da fila\n");
        printf("2 - Enviar peça da fila para pilha de reserva\n");
        printf("3 - Usar peça da pilha de reserva\n");
        printf("4 - Trocar peça da frente da fila com o topo da pilha\n");
        printf("5 - Trocar os 3 primeiros da fila com as 3 peças da pilha\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1: { // Jogar peça
                Peca p = removerFila(&fila);
                printf("Peça jogada: [%c %d]\n", p.nome, p.id);
                inserirFila(&fila, gerarPeca(geradorID++));
                break;
            }
            case 2: { // Reservar peça
                if (!pilhaCheia(&pilha)) {
                    Peca p = removerFila(&fila);
                    pushPilha(&pilha, p);
                    inserirFila(&fila, gerarPeca(geradorID++));
                } else {
                    printf("Pilha cheia! Não é possível reservar.\n");
                }
                break;
            }
            case 3: { // Usar peça da pilha
                if (!pilhaVazia(&pilha)) {
                    Peca p = popPilha(&pilha);
                    printf("Peça usada da pilha: [%c %d]\n", p.nome, p.id);
                } else {
                    printf("Pilha vazia! Nada para usar.\n");
                }
                break;
            }
            case 4: { // Troca simples
                if (trocarTopoFilaPilha(&fila, &pilha))
                    printf("Troca simples realizada.\n");
                else
                    printf("Não há peças suficientes para troca.\n");
                break;
            }
            case 5: { // Troca múltipla
                if (trocarTresFilaPilha(&fila, &pilha))
                    printf("Troca múltipla realizada.\n");
                else
                    printf("Não há peças suficientes para troca múltipla.\n");
                break;
            }
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }

    } while(opcao != 0);

    return 0;
}
