#ifndef BLACKJACK_HPP
#define BLACKJACK_HPP

#include "lista_estatica.hpp"
#include "lista_encadeada.hpp"
#include <string>

// estrutura de uma carta do baralho
struct carta {
    std::string valor; // valor da carta (ás, rei, etc)
    std::string naipe; // naipe da carta
    int pontos; // quantos pontos vale
};

// estrutura de um jogador
struct jogador {
    std::string nome; // nome do jogador
    lista_encadeada<carta> mao; // cartas na mão
    int pontos; // pontuação total
    bool ativo; // se ainda tá no jogo
};

// estrutura do baralho
struct baralho {
    lista_estatica<carta> cartas; // todas as cartas
    int posicao_atual; // qual carta vai ser comprada
};

// estrutura da mesa de jogo
struct mesa {
    lista_encadeada<std::string> log_partida; // histórico do jogo
    baralho baralho_jogo; // baralho sendo usado
    jogador dealer; // o dealer
    jogador jogador_humano; // o jogador
};

// funções do baralho
void inicializar_baralho(baralho &baralho);
void embaralhar_baralho(baralho &baralho);
carta comprar_carta(baralho &baralho);

// funções do jogo
void inicializar_jogo(mesa &mesa, std::string nome_jogador);
void dar_cartas_iniciais(mesa &mesa);
void jogador_comprar(mesa &mesa);
void dealer_jogar(mesa &mesa);
std::string determinar_vencedor(mesa mesa);
void mostrar_log(mesa mesa);

// funções de interface
void mostrar_carta(carta carta);
void mostrar_mao(jogador jogador);

#endif