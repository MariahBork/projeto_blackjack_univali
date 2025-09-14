#include "blackjack.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// inicia o baralho com todas as cartas
void inicializar_baralho(baralho &baralho) {
    string naipes[] = {"Copas", "Ouros", "Paus", "Espadas"};
    string valores[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    int pontos[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};

    // inicia a lista de cartas
    inicializar_lista_estatica(baralho.cartas);
    baralho.posicao_atual = 0;

    // preenche o baralho com todas as cartas
    for (string naipe : naipes) {
        for (int i = 0; i < 13; i++) {
            carta c;
            c.valor = valores[i];
            c.naipe = naipe;
            c.pontos = pontos[i];
            inserir_fim_lista_estatica(baralho.cartas, c);
        }
    }
}

// embaralha as cartas do baralho
void embaralhar_baralho(baralho &baralho) {
    srand(time(0)); // inicia a semente aleatória
    // embaralha trocando cartas aleatórias
    for (int i = 0; i < 1000; i++) {
        int pos1 = rand() % 52;
        int pos2 = rand() % 52;
        carta temp = baralho.cartas.elementos[pos1];
        baralho.cartas.elementos[pos1] = baralho.cartas.elementos[pos2];
        baralho.cartas.elementos[pos2] = temp;
    }
}

// compra uma carta do baralho
carta comprar_carta(baralho &baralho) {
    return baralho.cartas.elementos[baralho.posicao_atual++];
}

// inicia o jogo com as configurações iniciais
void inicializar_jogo(mesa &mesa, string nome_jogador) {
    // prepara o baralho
    inicializar_baralho(mesa.baralho_jogo);
    embaralhar_baralho(mesa.baralho_jogo);
    
    // configura o jogador
    mesa.jogador_humano.nome = nome_jogador;
    inicializar_lista_encadeada(mesa.jogador_humano.mao);
    mesa.jogador_humano.pontos = 0;
    mesa.jogador_humano.ativo = true;
    
    // configura o dealer
    mesa.dealer.nome = "Dealer";
    inicializar_lista_encadeada(mesa.dealer.mao);
    mesa.dealer.pontos = 0;
    mesa.dealer.ativo = true;
    
    // inicia o log do jogo
    inicializar_lista_encadeada(mesa.log_partida);
}

// mostra uma carta na tela
void mostrar_carta(carta carta) {
    cout << carta.valor << " de " << carta.naipe;
}

// mostra todas as cartas da mão de um jogador
void mostrar_mao(jogador jogador) {
    no<carta> *atual = jogador.mao.inicio;
    while (atual) {
        mostrar_carta(atual->info);
        if (atual->proximo) cout << ", ";
        atual = atual->proximo;
    }
    cout << " (total: " << jogador.pontos << " pontos)" << endl;
}

// distribui as cartas iniciais
void dar_cartas_iniciais(mesa &mesa) {
    // dá duas cartas pro jogador
    for (int i = 0; i < 2; i++) {
        carta c = comprar_carta(mesa.baralho_jogo);
        inserir_fim_lista_encadeada(mesa.jogador_humano.mao, c);
        mesa.jogador_humano.pontos += c.pontos;
    }
    
    // dá duas cartas pro dealer
    for (int i = 0; i < 2; i++) {
        carta c = comprar_carta(mesa.baralho_jogo);
        inserir_fim_lista_encadeada(mesa.dealer.mao, c);
        mesa.dealer.pontos += c.pontos;
    }
    
    // registra as cartas iniciais no log
    string msg_jogador = mesa.jogador_humano.nome + " recebeu: ";
    no<carta> *atual = mesa.jogador_humano.mao.inicio;
    while (atual) {
        msg_jogador += atual->info.valor + " de " + atual->info.naipe;
        if (atual->proximo) msg_jogador += ", ";
        atual = atual->proximo;
    }
    inserir_fim_lista_encadeada(mesa.log_partida, msg_jogador);
    
    string msg_dealer = "Dealer recebeu: " + mesa.dealer.mao.inicio->info.valor + 
                       " de " + mesa.dealer.mao.inicio->info.naipe + " e [carta oculta]";
    inserir_fim_lista_encadeada(mesa.log_partida, msg_dealer);
}

// jogador compra uma carta
void jogador_comprar(mesa &mesa) {
    carta c = comprar_carta(mesa.baralho_jogo);
    inserir_fim_lista_encadeada(mesa.jogador_humano.mao, c);
    mesa.jogador_humano.pontos += c.pontos;
    
    // registra no log
    string msg = mesa.jogador_humano.nome + " comprou: ";
    msg += c.valor + " de " + c.naipe + " - pontuação: " + to_string(mesa.jogador_humano.pontos);
    inserir_fim_lista_encadeada(mesa.log_partida, msg);
    
    // verifica se estourou
    if (mesa.jogador_humano.pontos > 21) {
        mesa.jogador_humano.ativo = false;
        string msg_estouro = mesa.jogador_humano.nome + " estourou com " + to_string(mesa.jogador_humano.pontos) + " pontos!";
        inserir_fim_lista_encadeada(mesa.log_partida, msg_estouro);
    }
}

// dealer joga automaticamente
void dealer_jogar(mesa &mesa) {
    // revela a segunda carta do dealer
    string msg_revela = "Dealer revela: " + mesa.dealer.mao.inicio->proximo->info.valor + 
                       " de " + mesa.dealer.mao.inicio->proximo->info.naipe;
    inserir_fim_lista_encadeada(mesa.log_partida, msg_revela);
    
    string msg_pontos = "Dealer tem " + to_string(mesa.dealer.pontos) + " pontos";
    inserir_fim_lista_encadeada(mesa.log_partida, msg_pontos);
    
    // dealer compra até ter 17 ou mais
    while (mesa.dealer.pontos < 17) {
        carta c = comprar_carta(mesa.baralho_jogo);
        inserir_fim_lista_encadeada(mesa.dealer.mao, c);
        mesa.dealer.pontos += c.pontos;
        
        // registra no log
        string msg = "Dealer comprou: ";
        msg += c.valor + " de " + c.naipe + " - pontuação: " + to_string(mesa.dealer.pontos);
        inserir_fim_lista_encadeada(mesa.log_partida, msg);
    }
    
    // verifica se estourou
    if (mesa.dealer.pontos > 21) {
        mesa.dealer.ativo = false;
        string msg_estouro = "Dealer estourou com " + to_string(mesa.dealer.pontos) + " pontos!";
        inserir_fim_lista_encadeada(mesa.log_partida, msg_estouro);
    } else {
        string msg_para = "Dealer para com " + to_string(mesa.dealer.pontos) + " pontos";
        inserir_fim_lista_encadeada(mesa.log_partida, msg_para);
    }
}

// decide quem ganhou o jogo
string determinar_vencedor(mesa mesa) {
    if (!mesa.jogador_humano.ativo) return "Dealer";
    if (!mesa.dealer.ativo) return mesa.jogador_humano.nome;
    
    if (mesa.jogador_humano.pontos > mesa.dealer.pontos) {
        return mesa.jogador_humano.nome;
    } else if (mesa.dealer.pontos > mesa.jogador_humano.pontos) {
        return "Dealer";
    } else {
        return "Empate";
    }
}

// mostra o histórico do jogo
void mostrar_log(mesa mesa) {
    cout << "\n=== HISTÓRICO DA PARTIDA ===" << endl;
    no<string> *atual = mesa.log_partida.inicio;
    while (atual) {
        cout << "• " << atual->info << endl;
        atual = atual->proximo;
    }
    cout << "=============================" << endl;
}