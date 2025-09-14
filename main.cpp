#include "blackjack.hpp"  
#include <iostream>  
using namespace std;  

// mostra o menu principal
void mostrar_menu() {
    cout << "\n===================================" << endl;  
    cout << "            BLACKJACK" << endl;  
    cout << "===================================" << endl;  
    cout << "1. Jogar" << endl;  
    cout << "2. Como jogar" << endl;  
    cout << "3. Créditos" << endl;  
    cout << "4. Sair" << endl;  
    cout << "===================================" << endl;  
    cout << "Escolha uma opção: ";  
}

// mostra as regras do jogo
void mostrar_como_jogar() {
    cout << "\n===================================" << endl;  
    cout << "           COMO JOGAR" << endl;  
    cout << "===================================" << endl;  
    cout << "- Objetivo: Ficar mais perto de 21 que o dealer" << endl;  
    cout << "- Cartas valem seu valor numérico" << endl;  
    cout << "- J, Q, K valem 10 pontos" << endl;  
    cout << "- Ás vale 1 ou 11 pontos (automaticamente)" << endl;  
    cout << "- Se estourar 21 pontos, perde automaticamente" << endl;  
    cout << "- Dealer para de comprar aos 17 pontos" << endl;  
    cout << "===================================" << endl; 
    cout << "\nPressione Enter para continuar...";  
    cin.ignore();  // limpa o buffer do teclado
    cin.get();  // espera o usuário pressionar enter
}

// mostra os créditos do jogo
void mostrar_creditos() {
    cout << "\n===================================" << endl;  
    cout << "            CRÉDITOS" << endl;  
    cout << "===================================" << endl;  
    cout << "Desenvolvido por:" << endl;  
    cout << "- Mariah Theodora Gondim Bork" << endl;  
    cout << "- Leandro Gabardo" << endl;  
    cout << "Para a disciplina de Estruturas de Dados" << endl;  
    cout << "===================================" << endl; 
    cout << "\nPressione Enter para continuar...";  
    cin.ignore();  // limpa o buffer do teclado
    cin.get();  // espera o usuário pressionar enter
}

// executa uma partida completa
void jogar_partida() {
    string nome_jogador;  
    cout << "\n===================================" << endl;  
    cout << "          NOVA PARTIDA" << endl;  
    cout << "===================================" << endl;  
    cout << "Digite seu nome: ";  
    cin >> nome_jogador;  

    mesa mesa;  // cria uma mesa de jogo
    inicializar_jogo(mesa, nome_jogador);  // inicia o jogo
    dar_cartas_iniciais(mesa);  // distribui as cartas iniciais

    // turno do jogador
    char escolha;  // variável para armazenar a escolha do jogador
    while (mesa.jogador_humano.ativo && mesa.jogador_humano.pontos < 21) {  // enquanto o jogador estiver ativo e não estourou
        cout << "\n-----------------------------------" << endl; 
        cout << "Sua mão: ";  
        mostrar_mao(mesa.jogador_humano);  // exibe as cartas do jogador
        cout << "Mão do dealer: ";  
        mostrar_carta(mesa.dealer.mao.inicio->info);  // exibe a primeira carta do dealer
        cout << " e [Carta Oculta]" << endl;  
        cout << "-----------------------------------" << endl;  
        
        cout << "Deseja comprar mais uma carta? (s/n): ";  
        cin >> escolha;  
        
        if (escolha == 's' || escolha == 'S') {  // se escolheu sim
            jogador_comprar(mesa);  // compra uma carta
        } else {  // se escolheu não
            string msg_para = mesa.jogador_humano.nome + " para com " + to_string(mesa.jogador_humano.pontos) + " pontos";  // mensagem de parada
            inserir_fim_lista_encadeada(mesa.log_partida, msg_para);  // registra no histórico
            break;  
        }
    }

    // turno do dealer apenas se o jogador não estourou
    if (mesa.jogador_humano.ativo) {  // se o jogador ainda está ativo
        cout << "\n-----------------------------------" << endl;  
        cout << "Turno do Dealer..." << endl;  
        cout << "-----------------------------------" << endl;  
        dealer_jogar(mesa);  // dealer joga automaticamente
    }

    // resultado final
    cout << "\n===================================" << endl;  
    cout << "          RESULTADO FINAL" << endl;  
    cout << "===================================" << endl;  
    cout << "Sua mão final: ";  
    mostrar_mao(mesa.jogador_humano);  // exibe as cartas do jogador
    cout << "Mão do dealer: ";  
    mostrar_mao(mesa.dealer);  // exibe as cartas do dealer
    
    string vencedor = determinar_vencedor(mesa);  // determina o vencedor
    cout << "Vencedor: " << vencedor << "!" << endl;  
    
    // registra no log
    string msg = "Resultado: " + vencedor;  
    inserir_fim_lista_encadeada(mesa.log_partida, msg);  // registra no histórico
    
    mostrar_log(mesa);  // mostra o histórico da partida
    
    cout << "Pressione Enter para continuar...";  
    cin.ignore();  // limpa o buffer do teclado
    cin.get();  // espera o usuário pressionar enter
}

// função principal
int main() {
    int opcao;  
    do {  // loop do menu
        mostrar_menu();  
        cin >> opcao;  
        
        switch (opcao) {  // verifica a opção escolhida
            case 1:  // se escolheu jogar
                jogar_partida();  
                break;  
            case 2:  // se escolheu como jogar
                mostrar_como_jogar();  
                break;  
            case 3:  // se escolheu créditos
                mostrar_creditos();  
                break;  
            case 4:  // se escolheu sair
                cout << "\nObrigado por jogar! Até a próxima!" << endl;  
                break;  
            default:  // se escolheu uma opção inválida
                cout << "\nOpção inválida! Tente novamente." << endl;  
                cout << "Pressione Enter para continuar...";  
                cin.ignore();  // limpa o buffer do teclado
                cin.get();  // espera o usuário pressionar enter
        }
    } while (opcao != 4);  // repete até o usuário escolher sair

    return 0;  
}