#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Estruturas Base ---

typedef struct No {
    char texto[100]; // Usado para Undo, Navegação e Auditoria
    struct No *proximo;
} No;

typedef struct {
    No *topo;
} Pilha;

// Estrutura específica para o Conversor Binário e Criptografia
typedef struct NoChar {
    char dado;
    struct NoChar *proximo;
} NoChar;

typedef struct {
    NoChar *topo;
} PilhaChar;

// --- Funções de Gerenciamento (Parte 1) ---

void inicializar(Pilha *p) { p->topo = NULL; }

// 01. Push e Pop (Undo)
void push(Pilha *p, char *conteudo) {
    No *novo = (No*) malloc(sizeof(No));
    if (!novo) {
        printf("Erro: Falha de alocacao.\n");
        return;
    }
    strncpy(novo->texto, conteudo, 99);
    novo->proximo = p->topo;
    p->topo = novo;
}

void pop(Pilha *p) {
    if (p->topo == NULL) {
        printf("Erro: Nao ha acoes para desfazer.\n");
        return;
    }
    No *aux = p->topo;
    p->topo = aux->proximo;
    free(aux);
}

// 02. Peek (Navegação)
void peek(Pilha *p) {
    if (p->topo == NULL) {
        printf("Pilha vazia.\n");
        return;
    }
    printf("Topo atual: %s\n", p->topo->texto);
}

// 03. Clear (Gerenciador de Desalocação)
void limpar_pilha(Pilha *p) {
    size_t memoriaLiberada = 0;
    while (p->topo != NULL) {
        No *aux = p->topo;
        p->topo = aux->proximo;
        memoriaLiberada += sizeof(No);
        free(aux);
    }
    printf("Limpeza concluida. Total liberado: %zu bytes.\n", memoriaLiberada);
}

// 04. Count (Auditoria)
int contar_elementos(Pilha *p) {
    int contador = 0;
    No *atual = p->topo;
    while (atual != NULL) {
        contador++;
        atual = atual->proximo;
    }
    return contador;
}

// --- Lógica Aplicada (Parte 2) ---

// 05. Comparison (Sincronização)
int comparar_pilhas(Pilha *p1, Pilha *p2) {
    No *atual1 = p1->topo;
    No *atual2 = p2->topo;
    
    while (atual1 != NULL && atual2 != NULL) {
        if (strcmp(atual1->texto, atual2->texto) != 0) return 0;
        atual1 = atual1->proximo;
        atual2 = atual2->proximo;
    }
    return (atual1 == NULL && atual2 == NULL);
}

// 06. Criptografia Reversa (Pilha de Char)
void inverter_string(char *frase) {
    PilhaChar p = {NULL};
    for (int i = 0; frase[i] != '\0'; i++) {
        NoChar *novo = (NoChar*) malloc(sizeof(NoChar));
        novo->dado = frase[i];
        novo->proximo = p.topo;
        p.topo = novo;
    }
    
    printf("Mensagem Cifrada: ");
    while (p.topo != NULL) {
        NoChar *aux = p.topo;
        printf("%c", aux->dado);
        p.topo = aux->proximo;
        free(aux);
    }
    printf("\n");
}

// 07. Conversor de Base Binária
void decimal_para_binario(int decimal) {
    PilhaChar p = {NULL};
    if (decimal == 0) { printf("0"); return; }
    
    int num = decimal;
    while (num > 0) {
        NoChar *novo = (NoChar*) malloc(sizeof(NoChar));
        novo->dado = (num % 2) + '0'; // Converte 0 ou 1 para char '0' ou '1'
        novo->proximo = p.topo;
        p.topo = novo;
        num /= 2;
    }

    printf("Decimal %d em Binario: ", decimal);
    while (p.topo != NULL) {
        NoChar *aux = p.topo;
        printf("%c", aux->dado);
        p.topo = aux->proximo;
        free(aux);
    }
    printf("\n");
}

// --- Teste do Sistema ---

int main() {
    Pilha historico;
    inicializar(&historico);

    // Teste 01 & 02
    push(&historico, "www.google.com");
    push(&historico, "www.github.com");
    peek(&historico);

    // Teste 04
    printf("Total de paginas: %d\n", contar_elementos(&historico));

    // Teste 06
    inverter_string("ESTRUTURA");

    // Teste 07
    decimal_para_binario(25);

    // Tete 03
    limpar_pilha(&historico);

    return 0;
}