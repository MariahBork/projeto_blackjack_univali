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
    cin.ignore();
    cin.get();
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
    cin.ignore();
    cin.get();
}

// executa uma partida completa
void jogar_partida() {
    string nome_jogador;
    cout << "\n===================================" << endl;
    cout << "          NOVA PARTIDA" << endl;
    cout << "===================================" << endl;
    cout << "Digite seu nome: ";
    cin >> nome_jogador;

    mesa mesa;
    inicializar_jogo(mesa, nome_jogador);
    dar_cartas_iniciais(mesa);

    // turno do jogador
    char escolha;
    while (mesa.jogador_humano.ativo && mesa.jogador_humano.pontos < 21) {
        cout << "\n-----------------------------------" << endl;
        cout << "Sua mão: ";
        mostrar_mao(mesa.jogador_humano);
        cout << "Mão do dealer: ";
        mostrar_carta(mesa.dealer.mao.inicio->info);
        cout << " e [Carta Oculta]" << endl;
        cout << "-----------------------------------" << endl;
        
        cout << "Deseja comprar mais uma carta? (s/n): ";
        cin >> escolha;
        
        if (escolha == 's' || escolha == 'S') {
            jogador_comprar(mesa);
        } else {
            string msg_para = mesa.jogador_humano.nome + " para com " + to_string(mesa.jogador_humano.pontos) + " pontos";
            inserir_fim_lista_encadeada(mesa.log_partida, msg_para);
            break;
        }
    }

    // turno do dealer apenas se o jogador não estourou
    if (mesa.jogador_humano.ativo) {
        cout << "\n-----------------------------------" << endl;
        cout << "Turno do Dealer..." << endl;
        cout << "-----------------------------------" << endl;
        dealer_jogar(mesa);
    }

    // resultado final
    cout << "\n===================================" << endl;
    cout << "          RESULTADO FINAL" << endl;
    cout << "===================================" << endl;
    cout << "Sua mão final: ";
    mostrar_mao(mesa.jogador_humano);
    cout << "Mão do dealer: ";
    mostrar_mao(mesa.dealer);
    
    string vencedor = determinar_vencedor(mesa);
    cout << "Vencedor: " << vencedor << "!" << endl;
    
    // registra no log
    string msg = "Resultado: " + vencedor;
    inserir_fim_lista_encadeada(mesa.log_partida, msg);
    
    mostrar_log(mesa);
    
    cout << "Pressione Enter para continuar...";
    cin.ignore();
    cin.get();
}

// função principal
int main() {
    int opcao;
    do {
        mostrar_menu();
        cin >> opcao;
        
        switch (opcao) {
            case 1:
                jogar_partida();
                break;
            case 2:
                mostrar_como_jogar();
                break;
            case 3:
                mostrar_creditos();
                break;
            case 4:
                cout << "\nObrigado por jogar! Até a próxima!" << endl;
                break;
            default:
                cout << "\nOpção inválida! Tente novamente." << endl;
                cout << "Pressione Enter para continuar...";
                cin.ignore();
                cin.get();
        }
    } while (opcao != 4);

    return 0;
}