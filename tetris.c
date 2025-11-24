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
// PROJETO: CÓDIGO DA ILHA - EDIÇÃO TETRIS-STACK NOVATO
// Autor: Fabrício Vieira de Souza
// Data: 24/11/2025
// Objetivo: criar um programa em C que simula uma fila de peças do Tetris Stack.
// https://github.com/EstruturaDados/tetris-guitfab
// ============================================================================

#include <stdio.h>
#include <stdlib.h>

#define MAX 5

// Struct que representa a peça do Tetris
typedef struct
{
    char nome; // tipo da peça: 'I', 'O', 'T', 'L'
    int id;    // identificador único
} Peca;

// Struct da fila circular
typedef struct
{
    Peca itens[MAX];
    int inicio;
    int fim;
    int total;
} Fila;

// Inicializa a fila deixando todos os controles no estado padrão
void inicializarFila(Fila *f)
{
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *f)
{
    return f->total == MAX;
}

// Verifica se a fila está vazia
int filaVazia(Fila *f)
{
    return f->total == 0;
}

// Insere peça no final da fila
void inserir(Fila *f, Peca p)
{
    if (filaCheia(f))
    {
        printf("FILA CHEIA. NAO E POSSIVEL INSERIR.\n");
        return;
    }

    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % MAX;
    f->total++;
}

// Remove a peça da frente da fila
void remover(Fila *f, Peca *p)
{
    if (filaVazia(f))
    {
        printf("FILA VAZIA. NAO E POSSIVEL REMOVER.\n");
        return;
    }

    *p = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % MAX;
    f->total--;
}

// Exibe toda a fila com nome e id das peças
void mostrarFila(Fila *f)
{
    printf("FILA DE PECAS: ");

    int idx = f->inicio;
    for (int i = 0; i < f->total; i++)
    {
        printf("[%c %d] ", f->itens[idx].nome, f->itens[idx].id);
        idx = (idx + 1) % MAX;
    }

    printf("\n");
}

// Gera automaticamente uma peca nova com tipo e id
Peca gerarPeca(int idAtual)
{
    Peca nova;

    // Tipos possíveis das peças
    char tipos[4] = {'I', 'O', 'T', 'L'};

    // Seleciona tipo baseado no id, apenas para variar
    nova.nome = tipos[idAtual % 4];
    nova.id = idAtual;

    return nova;
}

// Programa principal com menu
int main()
{
    Fila f;
    inicializarFila(&f);

    int opcao;
    int geradorID = 0; // contador simples para gerar IDs únicos

    // Pré-carrega 5 peças iniciais, conforme pedido do desafio
    for (int i = 0; i < MAX; i++)
    {
        Peca p = gerarPeca(geradorID++);
        inserir(&f, p);
    }

    do
    {
        printf("\n--- MENU DE OPCOES ---\n");
        printf("1 - Jogar peca (dequeue)\n");
        printf("2 - Inserir nova peca (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1)
        {
            Peca removida;
            remover(&f, &removida);
            printf("PECA JOGADA: [%c %d]\n", removida.nome, removida.id);
            mostrarFila(&f);
        }
        else if (opcao == 2)
        {
            Peca nova = gerarPeca(geradorID++);
            inserir(&f, nova);
            mostrarFila(&f);
        }

    } while (opcao != 0);

    return 0;
}




