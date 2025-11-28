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

//-------------------------------------------------------------------------------------------------
// ============================================================================
// PROJETO: CÓDIGO DA ILHA - EDIÇÃO TETRIS-STACK aventureiro
// Autor: Fabrício Vieira de Souza
// Data: 24/11/2025
// Objetivo: criar um programa em C que simula uma fila de peças do Tetris Stack.
// https://github.com/EstruturaDados/tetris-guitfab
// ============================================================================

#include <stdio.h>
#include <stdlib.h>

#define MAX_FILA 5       // Tamanho fixo da fila
#define MAX_PILHA 3      // Capacidade máxima da pilha de reserva

// Struct que representa a peça do Tetris
typedef struct {
    char nome;   // Tipo da peça: 'I', 'O', 'T', 'L'
    int id;      // Identificador único
} Peca;

// --- Fila Circular ---
typedef struct {
    Peca itens[MAX_FILA];
    int inicio;
    int fim;
    int total;
} Fila;

// Inicializa a fila
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *f) {
    return f->total == MAX_FILA;
}

// Verifica se a fila está vazia
int filaVazia(Fila *f) {
    return f->total == 0;
}

// Insere peça no final da fila (enqueue)
void inserirFila(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("FILA CHEIA. NAO E POSSIVEL INSERIR.\n");
        return;
    }
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % MAX_FILA;
    f->total++;
}

// Remove peça da frente da fila (dequeue)
void removerFila(Fila *f, Peca *p) {
    if (filaVazia(f)) {
        printf("FILA VAZIA. NAO E POSSIVEL REMOVER.\n");
        return;
    }
    *p = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_FILA;
    f->total--;
}

// Exibe a fila
void mostrarFila(Fila *f) {
    printf("FILA: ");
    int idx = f->inicio;
    for (int i = 0; i < f->total; i++) {
        printf("[%c %d] ", f->itens[idx].nome, f->itens[idx].id);
        idx = (idx + 1) % MAX_FILA;
    }
    printf("\n");
}

// --- Pilha de Reserva ---
typedef struct {
    Peca itens[MAX_PILHA];
    int topo;
} Pilha;

// Inicializa a pilha
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// Verifica se pilha está cheia
int pilhaCheia(Pilha *p) {
    return p->topo == MAX_PILHA - 1;
}

// Verifica se pilha está vazia
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

// Adiciona peça na pilha (push)
void push(Pilha *p, Peca nova) {
    if (pilhaCheia(p)) {
        printf("PILHA CHEIA. NAO E POSSIVEL ADICIONAR.\n");
        return;
    }
    p->topo++;
    p->itens[p->topo] = nova;
}

// Remove peça do topo da pilha (pop)
void pop(Pilha *p, Peca *removida) {
    if (pilhaVazia(p)) {
        printf("PILHA VAZIA. NAO E POSSIVEL REMOVER.\n");
        return;
    }
    *removida = p->itens[p->topo];
    p->topo--;
}

// Exibe pilha de reserva
void mostrarPilha(Pilha *p) {
    printf("PILHA (Topo->Base): ");
    for (int i = p->topo; i >= 0; i--) {
        printf("[%c %d] ", p->itens[i].nome, p->itens[i].id);
    }
    printf("\n");
}

// Gera peça automaticamente
Peca gerarPeca(int idAtual) {
    Peca nova;
    char tipos[4] = {'I', 'O', 'T', 'L'};
    nova.nome = tipos[idAtual % 4];  // Escolha do tipo baseada no ID
    nova.id = idAtual;
    return nova;
}

// Exibe estado atual do sistema
void mostrarSistema(Fila *f, Pilha *p) {
    mostrarFila(f);
    mostrarPilha(p);
}

// --- Programa principal ---
int main() {
    Fila fila;
    Pilha pilha;
    int geradorID = 0;
    int opcao;

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Pré-carrega a fila com peças iniciais
    for (int i = 0; i < MAX_FILA; i++) {
        Peca p = gerarPeca(geradorID++);
        inserirFila(&fila, p);
    }

    do {
        // Menu do jogador
        printf("\n--- MENU ---\n");
        printf("1 - Jogar peça\n");
        printf("2 - Reservar peça\n");
        printf("3 - Usar peça reservada\n");
        printf("4 - Exibir estado\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            // Jogar peça: remove da fila e descarta
            Peca jogada;
            removerFila(&fila, &jogada);
            printf("PECA JOGADA: [%c %d]\n", jogada.nome, jogada.id);

            // Gera nova peça para manter a fila cheia
            inserirFila(&fila, gerarPeca(geradorID++));
        }
        else if (opcao == 2) {
            // Reservar peça: remove da fila e adiciona na pilha
            Peca reserva;
            removerFila(&fila, &reserva);
            push(&pilha, reserva);

            // Gera nova peça para manter a fila cheia
            inserirFila(&fila, gerarPeca(geradorID++));
        }
        else if (opcao == 3) {
            // Usar peça da pilha de reserva
            Peca usada;
            pop(&pilha, &usada);
            printf("PECA USADA DA RESERVA: [%c %d]\n", usada.nome, usada.id);
        }
        else if (opcao == 4) {
            // Exibir estado atual
            mostrarSistema(&fila, &pilha);
        }

    } while (opcao != 0);

    return 0;
}

