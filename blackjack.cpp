#include "blackjack.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// inicia o baralho com todas as cartas
void inicializar_baralho(baralho &baralho) {
    string naipes[] = {"Copas", "Ouros", "Paus", "Espadas"};  // todos os naipes do baralho
    string valores[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};  // todos os valores das cartas
    int pontos[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};  // pontos de cada carta

    // inicia a lista de cartas
    inicializar_lista_estatica(baralho.cartas);  // prepara a lista do baralho
    baralho.posicao_atual = 0;  // começa da primeira carta

    // preenche o baralho com todas as cartas
    for (string naipe : naipes) {  // para cada naipe
        for (int i = 0; i < 13; i++) {  // para cada valor de carta
            carta c;  // cria uma carta nova
            c.valor = valores[i];  // define o valor da carta
            c.naipe = naipe;  // define o naipe da carta
            c.pontos = pontos[i];  // define os pontos da carta
            inserir_fim_lista_estatica(baralho.cartas, c);  // coloca a carta no baralho
        }
    }
}

// embaralha as cartas do baralho
void embaralhar_baralho(baralho &baralho) {
    srand(time(0)); // inicia a semente aleatória baseada no tempo
    // embaralha trocando cartas aleatórias 1000 vezes
    for (int i = 0; i < 1000; i++) {
        int pos1 = rand() % 52;  // pega uma posição aleatória
        int pos2 = rand() % 52;  // pega outra posição aleatória
        carta temp = baralho.cartas.elementos[pos1];  // guarda a carta da primeira posição
        baralho.cartas.elementos[pos1] = baralho.cartas.elementos[pos2];  // troca as cartas
        baralho.cartas.elementos[pos2] = temp;  // completa a troca
    }
}

// compra uma carta do baralho
carta comprar_carta(baralho &baralho) {
    return baralho.cartas.elementos[baralho.posicao_atual++];  // pega a próxima carta e avança
}

// inicia o jogo com as configurações iniciais
void inicializar_jogo(mesa &mesa, string nome_jogador) {
    // prepara o baralho
    inicializar_baralho(mesa.baralho_jogo);  // cria o baralho
    embaralhar_baralho(mesa.baralho_jogo);  // embaralha as cartas
    
    // configura o jogador
    mesa.jogador_humano.nome = nome_jogador;  // define o nome do jogador
    inicializar_lista_encadeada(mesa.jogador_humano.mao);  // prepara a mão do jogador
    mesa.jogador_humano.pontos = 0;  // começa com zero pontos
    mesa.jogador_humano.ativo = true;  // jogador começa ativo
    
    // configura o dealer
    mesa.dealer.nome = "Dealer";  // nome do dealer
    inicializar_lista_encadeada(mesa.dealer.mao);  // prepara a mão do dealer
    mesa.dealer.pontos = 0;  // começa com zero pontos
    mesa.dealer.ativo = true;  // dealer começa ativo
    
    // inicia o log do jogo
    inicializar_lista_encadeada(mesa.log_partida);  // prepara o histórico
}

// mostra uma carta na tela
void mostrar_carta(carta carta) {
    cout << carta.valor << " de " << carta.naipe;  // exibe o valor e naipe da carta
}

// mostra todas as cartas da mão de um jogador
void mostrar_mao(jogador jogador) {
    no<carta> *atual = jogador.mao.inicio;  // começa pela primeira carta
    while (atual) {  // enquanto tiver cartas
        mostrar_carta(atual->info);  // mostra a carta
        if (atual->proximo) cout << ", ";  // se não for a última, coloca vírgula
        atual = atual->proximo;  // vai para a próxima carta
    }
    cout << " (total: " << jogador.pontos << " pontos)" << endl;  // mostra a pontuação total
}

// distribui as cartas iniciais
void dar_cartas_iniciais(mesa &mesa) {
    // dá duas cartas pro jogador
    for (int i = 0; i < 2; i++) {
        carta c = comprar_carta(mesa.baralho_jogo);  // compra uma carta
        inserir_fim_lista_encadeada(mesa.jogador_humano.mao, c);  // coloca na mão do jogador
        mesa.jogador_humano.pontos += c.pontos;  // atualiza a pontuação
    }
    
    // dá duas cartas pro dealer
    for (int i = 0; i < 2; i++) {
        carta c = comprar_carta(mesa.baralho_jogo);  // compra uma carta
        inserir_fim_lista_encadeada(mesa.dealer.mao, c);  // coloca na mão do dealer
        mesa.dealer.pontos += c.pontos;  // atualiza a pontuação
    }
    
    // registra as cartas iniciais no log
    string msg_jogador = mesa.jogador_humano.nome + " recebeu: ";  // começa a mensagem do jogador
    no<carta> *atual = mesa.jogador_humano.mao.inicio;  // pega a primeira carta do jogador
    while (atual) {  // enquanto tiver cartas
        msg_jogador += atual->info.valor + " de " + atual->info.naipe;  // adiciona info da carta
        if (atual->proximo) msg_jogador += ", ";  // se não for a última, adiciona vírgula
        atual = atual->proximo;  // vai para a próxima carta
    }
    inserir_fim_lista_encadeada(mesa.log_partida, msg_jogador);  // registra no histórico
    
    string msg_dealer = "Dealer recebeu: " + mesa.dealer.mao.inicio->info.valor + 
                       " de " + mesa.dealer.mao.inicio->info.naipe + " e [carta oculta]";  // mensagem do dealer
    inserir_fim_lista_encadeada(mesa.log_partida, msg_dealer);  // registra no histórico
}

// jogador compra uma carta
void jogador_comprar(mesa &mesa) {
    carta c = comprar_carta(mesa.baralho_jogo);  // compra uma carta
    inserir_fim_lista_encadeada(mesa.jogador_humano.mao, c);  // coloca na mão do jogador
    mesa.jogador_humano.pontos += c.pontos;  // atualiza a pontuação
    
    // registra no log
    string msg = mesa.jogador_humano.nome + " comprou: ";  // começa a mensagem
    msg += c.valor + " de " + c.naipe + " - pontuação: " + to_string(mesa.jogador_humano.pontos);  // completa a mensagem
    inserir_fim_lista_encadeada(mesa.log_partida, msg);  // registra no histórico
    
    // verifica se estourou
    if (mesa.jogador_humano.pontos > 21) {
        mesa.jogador_humano.ativo = false;  // jogador perde
        string msg_estouro = mesa.jogador_humano.nome + " estourou com " + to_string(mesa.jogador_humano.pontos) + " pontos!";  // mensagem de estouro
        inserir_fim_lista_encadeada(mesa.log_partida, msg_estouro);  // registra no histórico
    }
}

// dealer joga automaticamente
void dealer_jogar(mesa &mesa) {
    // revela a segunda carta do dealer
    string msg_revela = "Dealer revela: " + mesa.dealer.mao.inicio->proximo->info.valor + 
                       " de " + mesa.dealer.mao.inicio->proximo->info.naipe;  // mensagem de revelação
    inserir_fim_lista_encadeada(mesa.log_partida, msg_revela);  // registra no histórico
    
    string msg_pontos = "Dealer tem " + to_string(mesa.dealer.pontos) + " pontos";  // mensagem de pontos
    inserir_fim_lista_encadeada(mesa.log_partida, msg_pontos);  // registra no histórico
    
    // dealer compra até ter 17 ou mais
    while (mesa.dealer.pontos < 17) {
        carta c = comprar_carta(mesa.baralho_jogo);  // compra uma carta
        inserir_fim_lista_encadeada(mesa.dealer.mao, c);  // coloca na mão do dealer
        mesa.dealer.pontos += c.pontos;  // atualiza a pontuação
        
        // registra no log
        string msg = "Dealer comprou: ";  // começa a mensagem
        msg += c.valor + " de " + c.naipe + " - pontuação: " + to_string(mesa.dealer.pontos);  // completa a mensagem
        inserir_fim_lista_encadeada(mesa.log_partida, msg);  // registra no histórico
    }
    
    // verifica se estourou
    if (mesa.dealer.pontos > 21) {
        mesa.dealer.ativo = false;  // dealer perde
        string msg_estouro = "Dealer estourou com " + to_string(mesa.dealer.pontos) + " pontos!";  // mensagem de estouro
        inserir_fim_lista_encadeada(mesa.log_partida, msg_estouro);  // registra no histórico
    } else {
        string msg_para = "Dealer para com " + to_string(mesa.dealer.pontos) + " pontos";  // mensagem de parada
        inserir_fim_lista_encadeada(mesa.log_partida, msg_para);  // registra no histórico
    }
}

// decide quem ganhou o jogo
string determinar_vencedor(mesa mesa) {
    if (!mesa.jogador_humano.ativo) return "Dealer";  // se jogador estourou, dealer ganha
    if (!mesa.dealer.ativo) return mesa.jogador_humano.nome;  // se dealer estourou, jogador ganha
    
    if (mesa.jogador_humano.pontos > mesa.dealer.pontos) {
        return mesa.jogador_humano.nome;  // jogador tem mais pontos
    } else if (mesa.dealer.pontos > mesa.jogador_humano.pontos) {
        return "Dealer";  // dealer tem mais pontos
    } else {
        return "Empate";  // empate
    }
}

// mostra o histórico do jogo
void mostrar_log(mesa mesa) {
    cout << "\n=== HISTÓRICO DA PARTIDA ===" << endl;  
    no<string> *atual = mesa.log_partida.inicio;  // pega o primeiro registro
    while (atual) {  // enquanto tiver registros
        cout << "• " << atual->info << endl;  // mostra o registro
        atual = atual->proximo;  // vai para o próximo registro
    }
    cout << "=============================" << endl; 
}