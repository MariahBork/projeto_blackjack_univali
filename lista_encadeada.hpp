#ifndef LISTA_ENCADEADA_HPP
#define LISTA_ENCADEADA_HPP
#include <iostream>
using namespace std;

template <typename T>
struct no {
    T info;  // armazena a informação do nó
    no<T> *proximo;  // ponteiro para o próximo nó
};

template <typename T>
struct lista_encadeada {
    no<T> *inicio;  // ponteiro para o primeiro nó da lista
    int quantidade;  // contador de quantos elementos tem na lista
};

// inicia a lista vazia
template <typename T>
void inicializar_lista_encadeada(lista_encadeada<T> &lista) {
    lista.inicio = nullptr;  // começa sem nenhum nó
    lista.quantidade = 0;  // zero elementos na lista
}

// insere no final
template <typename T>
bool inserir_fim_lista_encadeada(lista_encadeada<T> &lista, T valor) {
    no<T> *novo = new no<T>;  // cria um novo nó
    if (!novo) return false;  // se não conseguir alocar memória, retorna erro
    novo->info = valor;  // coloca o valor no novo nó
    novo->proximo = nullptr;  // esse nó vai ser o último, então próximo é nulo
    
    if (!lista.inicio) {  // se a lista está vazia
        lista.inicio = novo;  // o novo nó é o primeiro
    } else {
        no<T> *atual = lista.inicio;  // começa do início
        while (atual->proximo) atual = atual->proximo;  // percorre até o último nó
        atual->proximo = novo;  // faz o último nó apontar para o novo
    }
    lista.quantidade++;  // aumenta o contador de elementos
    return true;  // sucesso
}

// insere no início
template <typename T>
bool inserir_inicio_lista_encadeada(lista_encadeada<T> &lista, T valor) {
    no<T> *novo = new no<T>;  // cria um novo nó
    if (!novo) return false;  // se não conseguir alocar memória, retorna erro
    novo->info = valor;  // coloca o valor no novo nó
    novo->proximo = lista.inicio;  // o novo nó aponta para o antigo início
    lista.inicio = novo;  // o início agora é o novo nó
    lista.quantidade++;  // aumenta o contador de elementos
    return true;  // sucesso
}

// insere em uma posição específica
template <typename T>
bool inserir_pos_lista_encadeada(lista_encadeada<T> &lista, T valor, int pos) {
    if (pos < 0 || pos > lista.quantidade) return false;  // verifica se a posição é válida
    if (pos == 0) return inserir_inicio_lista_encadeada(lista, valor);  // se for no início, usa função específica
    
    no<T> *novo = new no<T>;  // cria um novo nó
    if (!novo) return false;  // se não conseguir alocar memória, retorna erro
    novo->info = valor;  // coloca o valor no novo nó
    
    no<T> *atual = lista.inicio;  // começa do início
    for (int i = 0; i < pos-1; i++) atual = atual->proximo;  // percorre até a posição anterior à desejada
    
    novo->proximo = atual->proximo;  // o novo nó aponta para o próximo do atual
    atual->proximo = novo;  // o atual aponta para o novo nó
    lista.quantidade++;  // aumenta o contador de elementos
    return true;  // sucesso
}

// remove do final
template <typename T>
bool remover_fim_lista_encadeada(lista_encadeada<T> &lista, T &removido) {
    if (!lista.inicio) return false;  // se a lista está vazia, não tem o que remover
    
    if (lista.quantidade == 1) {  // se só tem um elemento
        removido = lista.inicio->info;  // pega a informação do único nó
        delete lista.inicio;  // libera a memória
        lista.inicio = nullptr;  // lista fica vazia
        lista.quantidade = 0;  // zera o contador
        return true;  // sucesso
    }
    
    no<T> *atual = lista.inicio;  // começa do início
    while (atual->proximo->proximo) atual = atual->proximo;  // percorre até o penúltimo nó
    
    removido = atual->proximo->info;  // pega a informação do último nó
    delete atual->proximo;  // libera a memória do último nó
    atual->proximo = nullptr;  // o penúltimo agora é o último
    lista.quantidade--;  // diminui o contador de elementos
    return true;  // sucesso
}

// remove do início
template <typename T>
bool remover_inicio_lista_encadeada(lista_encadeada<T> &lista, T &removido) {
    if (!lista.inicio) return false;  // se a lista está vazia, não tem o que remover
    
    no<T> *temp = lista.inicio;  // guarda o primeiro nó
    removido = temp->info;  // pega a informação do primeiro nó
    lista.inicio = temp->proximo;  // o início agora é o próximo
    delete temp;  // libera a memória do antigo primeiro
    lista.quantidade--;  // diminui o contador de elementos
    return true;  // sucesso
}

// remove de uma posição específica
template <typename T>
bool remover_pos_lista_encadeada(lista_encadeada<T> &lista, int pos, T &removido) {
    if (pos < 0 || pos >= lista.quantidade || !lista.inicio) return false;  // verifica se a posição é válida
    if (pos == 0) return remover_inicio_lista_encadeada(lista, removido);  // se for no início, usa função específica
    
    no<T> *atual = lista.inicio;  // começa do início
    for (int i = 0; i < pos-1; i++) atual = atual->proximo;  // percorre até a posição anterior à desejada
    
    no<T> *remover_no = atual->proximo;  // nó que vai ser removido
    removido = remover_no->info;  // pega a informação do nó a ser removido
    atual->proximo = remover_no->proximo;  // o atual aponta para o próximo do nó removido
    delete remover_no;  // libera a memória do nó
    lista.quantidade--;  // diminui o contador de elementos
    return true;  // sucesso
}

// pega o elemento da posição pedida
template <typename T>
T obter_elemento_lista_encadeada(lista_encadeada<T> lista, int pos) {
    no<T> *atual = lista.inicio;  // começa do início
    for (int i = 0; i < pos; i++) atual = atual->proximo;  // percorre até a posição desejada
    return atual->info;  // retorna a informação do nó naquela posição
}

// verifica se contém um elemento
template <typename T>
bool contem_lista_encadeada(lista_encadeada<T> lista, T valor) {
    no<T> *atual = lista.inicio;  // começa do início
    while (atual) {  // enquanto não chegar no final
        if (atual->info == valor) return true;  // se encontrou o valor, retorna verdadeiro
        atual = atual->proximo;  // vai para o próximo nó
    }
    return false;  // se não encontrou, retorna falso
}

// busca o índice de um elemento
template <typename T>
int indice_lista_encadeada(lista_encadeada<T> lista, T valor) {
    int i = 0;  // contador de posição
    no<T> *atual = lista.inicio;  // começa do início
    while (atual) {  // enquanto não chegar no final
        if (atual->info == valor) return i;  // se encontrou o valor, retorna a posição
        atual = atual->proximo;  // vai para o próximo nó
        i++;  // incrementa o contador de posição
    }
    return -1;  // se não encontrou, retorna -1
}

// imprime todos elementos da lista
template <typename T>
void imprimir_lista_encadeada(lista_encadeada<T> lista) {
    cout << "[";  
    no<T> *atual = lista.inicio;  // começa do início
    while (atual) {  // enquanto não chegar no final
        cout << atual->info;  // imprime a informação do nó
        if (atual->proximo) cout << ", ";  
        atual = atual->proximo;  // vai para o próximo nó
    }
    cout << "]" << endl;  
}

// libera toda a memória da lista encadeada
template <typename T>
void liberar_lista_encadeada(lista_encadeada<T> &lista) {
    no<T> *atual = lista.inicio;  // começa do início
    while (atual) {  // enquanto não chegar no final
        no<T> *temp = atual;  // guarda o nó atual
        atual = atual->proximo;  // vai para o próximo nó
        delete temp;  // libera a memória do nó guardado
    }
    lista.inicio = nullptr;  // lista fica vazia
    lista.quantidade = 0;  // zera o contador
}

#endif