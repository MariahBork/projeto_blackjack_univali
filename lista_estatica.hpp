#ifndef LISTA_ESTATICA_HPP
#define LISTA_ESTATICA_HPP

#define MAX 52 // tamanho máximo do baralho

template <typename T>
struct lista_estatica {
    T elementos[MAX]; // array para guardar os elementos
    int quantidade; // contador de elementos na lista
};

// inicia a lista vazia
template <typename T>
void inicializar_lista_estatica(lista_estatica<T> &lista) {
    lista.quantidade = 0; // começa com zero elementos
}

// insere um elemento no final da lista
template <typename T>
bool inserir_fim_lista_estatica(lista_estatica<T> &lista, T valor) {
    if (lista.quantidade == MAX) return false; // se tá cheio, não insere
    lista.elementos[lista.quantidade] = valor; // bota o valor no final
    lista.quantidade++; // aumenta o contador
    return true;
}

// pega um elemento da lista pela posição
template <typename T>
T obter_elemento_lista_estatica(lista_estatica<T> lista, int posicao) {
    return lista.elementos[posicao]; // devolve o elemento na posição pedida
}

#endif