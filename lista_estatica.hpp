#ifndef LISTA_ESTATICA_HPP
#define LISTA_ESTATICA_HPP
#define MAX 52 // define o tamanho máximo da lista (52 cartas no baralho)
#include <iostream>  
using namespace std;

template <typename T>
struct lista_estatica {
    T elementos[MAX];  // array que armazena os elementos da lista
    int quantidade;  // contador de quantos elementos tem na lista
};

// inicia a lista vazia
template <typename T>
void inicializar_lista_estatica(lista_estatica<T> &lista) {
    lista.quantidade = 0;  // zera o contador de elementos
}

// insere no fim da lista
template <typename T>
bool inserir_fim_lista_estatica(lista_estatica<T> &lista, T valor) {
    if (lista.quantidade == MAX) return false;  // se a lista tá cheia, não insere
    lista.elementos[lista.quantidade] = valor;  // bota o valor no final
    lista.quantidade++;  // aumenta o contador
    return true;  // deu certo
}

// insere no início da lista
template <typename T>
bool inserir_inicio_lista_estatica(lista_estatica<T> &lista, T valor) {
    if (lista.quantidade == MAX) return false;  // se a lista tá cheia, não insere
    for (int i = lista.quantidade; i > 0; i--)  // empurra todos os elementos pra frente
        lista.elementos[i] = lista.elementos[i-1];
    lista.elementos[0] = valor;  // bota o valor no começo
    lista.quantidade++;  // aumenta o contador
    return true;  // deu certo
}

// insere em uma posição específica
template <typename T>
bool inserir_pos_lista_estatica(lista_estatica<T> &lista, T valor, int pos) {
    if (lista.quantidade == MAX || pos < 0 || pos > lista.quantidade) return false;  // verifica se a posição é válida
    for (int i = lista.quantidade; i > pos; i--)  // empurra os elementos pra frente
        lista.elementos[i] = lista.elementos[i-1];
    lista.elementos[pos] = valor;  // bota o valor na posição certa
    lista.quantidade++;  // aumenta o contador
    return true;  // deu certo
}

// remove do final da lista
template <typename T>
bool remover_fim_lista_estatica(lista_estatica<T> &lista, T &removido) {
    if (lista.quantidade == 0) return false;  // se a lista tá vazia, não tem o que remover
    removido = lista.elementos[lista.quantidade-1];  // pega o último elemento
    lista.quantidade--;  // diminui o contador
    return true;  // deu certo
}

// remove do início da lista
template <typename T>
bool remover_inicio_lista_estatica(lista_estatica<T> &lista, T &removido) {
    if (lista.quantidade == 0) return false;  // se a lista tá vazia, não tem o que remover
    removido = lista.elementos[0];  // pega o primeiro elemento
    for (int i = 0; i < lista.quantidade-1; i++)  // puxa todos os elementos pra trás
        lista.elementos[i] = lista.elementos[i+1];
    lista.quantidade--;  // diminui o contador
    return true;  // deu certo
}

// remove de uma posição específica
template <typename T>
bool remover_pos_lista_estatica(lista_estatica<T> &lista, int pos, T &removido) {
    if (lista.quantidade == 0 || pos < 0 || pos >= lista.quantidade) return false;  // verifica se a posição é válida
    removido = lista.elementos[pos];  // pega o elemento da posição
    for (int i = pos; i < lista.quantidade - 1; i++)  // puxa os elementos pra trás a partir da posição
        lista.elementos[i] = lista.elementos[i+1];
    lista.quantidade--;  // diminui o contador
    return true;  // deu certo
}

// pega um elemento da lista pela posição
template <typename T>
T obter_elemento_lista_estatica(lista_estatica<T> lista, int posicao) {
    return lista.elementos[posicao];  // devolve o elemento na posição pedida
}

// verifica se a lista contém um elemento
template <typename T>
bool contem_lista_estatica(lista_estatica<T> lista, T valor) {
    for (int i = 0; i < lista.quantidade; i++)  // passa por todos os elementos
        if (lista.elementos[i] == valor)  // se achou o valor
            return true;  // avisa que achou
    return false;  // se não achou, avisa que não
}

// busca o índice de um elemento
template <typename T>
int indice_lista_estatica(lista_estatica<T> lista, T valor) {
    for (int i = 0; i < lista.quantidade; i++)  // passa por todos os elementos
        if (lista.elementos[i] == valor)  // se achou o valor
            return i;  // devolve a posição
    return -1;  // se não achou, devolve -1
}

// imprime todos elementos da lista
template <typename T>
void imprimir_lista_estatica(lista_estatica<T> lista) {
    cout << "[";  
    for (int i = 0; i < lista.quantidade; i++) {  // passa por todos os elementos
        cout << lista.elementos[i];  // imprime o elemento
        if (i < lista.quantidade - 1)  // se não é o último
            cout << ", "; 
    }
    cout << "]" << endl;  
}

#endif