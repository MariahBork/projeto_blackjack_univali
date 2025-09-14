#ifndef LISTA_ENCADEADA_HPP
#define LISTA_ENCADEADA_HPP

#include <string>

// estrutura de um nó da lista
template <typename T>
struct no {
    T info; // informação guardada no nó
    no<T> *proximo; // ponteiro pro próximo nó
};

// estrutura da lista encadeada
template <typename T>
struct lista_encadeada {
    no<T> *inicio; // ponteiro pro primeiro nó
    int quantidade; // quantos elementos tem na lista
};

// inicia a lista vazia
template <typename T>
void inicializar_lista_encadeada(lista_encadeada<T> &lista) {
    lista.inicio = nullptr; // não tem início ainda
    lista.quantidade = 0; // zero elementos
}

// insere um elemento no final da lista
template <typename T>
bool inserir_fim_lista_encadeada(lista_encadeada<T> &lista, T valor) {
    no<T> *novo_no = new no<T>; // cria um nó novo
    if (!novo_no) return false; // se não deu pra criar, retorna erro
    
    novo_no->info = valor; // bota o valor no nó
    novo_no->proximo = nullptr; // ele vai ser o último, então próximo é nullptr

    if (!lista.inicio) { // se a lista tá vazia
        lista.inicio = novo_no; // esse nó é o primeiro
    } else {
        no<T> *atual = lista.inicio; // começa do início
        while (atual->proximo) { // vai até o último nó
            atual = atual->proximo;
        }
        atual->proximo = novo_no; // faz o último apontar pro novo
    }
    lista.quantidade++; // aumenta o contador
    return true;
}

#endif