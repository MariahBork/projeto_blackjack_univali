# Blackjack

Blackjack in C++, played in the terminal. Built for a Data Structures assignment, the
interesting part is not the card game itself but the hand-written **linked list** the
player's hand and the match log are built on.

## The game

Each round the player receives two cards and chooses to hit or stand. The dealer plays
after, drawing until reaching 17. Aces count as 1 or 11, whichever keeps the hand from
busting. The winner is decided by comparison, accounting for a bust on either side.

At the end of every round the program prints a **play-by-play log** of what happened,
which is the linked list in action: each event (a draw, a stand, a reveal, a bust) is
appended as a node in order.

## Data structures

| Structure | File | Role |
|---|---|---|
| Static list | `lista_estatica.hpp` | Fixed-capacity list used where the maximum is known |
| Linked list | `lista_encadeada.hpp` | Player hand and match log, with dynamic nodes |
| Card and deck | `blackjack.cpp` | Suit, rank, value, shuffling and dealing |
| Game logic | `blackjack.cpp` | Scoring with flexible Ace, dealer rules, winner |

The linked list is generic (`no<string>` in the log, card nodes in the hand), so the same
structure backs two very different payloads.

## How to build and run

```bash
git clone https://github.com/MariahBork/projeto_blackjack_univali.git
cd projeto_blackjack_univali
g++ -std=c++17 blackjack.cpp main.cpp -o blackjack
./blackjack
```

Both sources are required: `main.cpp` is only the menu and the round flow, the rules live
in `blackjack.cpp`.

## Example round

```
===================================
          NOVA PARTIDA
===================================
Digite seu nome: Mariah
Sua mão: K de Copas, 10 de Copas (total: 20 pontos)
Mão do dealer: J de Paus e [Carta Oculta]

Deseja comprar mais uma carta? (s/n): n

Sua mão final: K de Copas, 10 de Copas (total: 20 pontos)
Mão do dealer: J de Paus, 6 de Ouros, 4 de Copas (total: 20 pontos)
Vencedor: Empate!

=== HISTÓRICO DA PARTIDA ===
• Mariah recebeu: K de Copas, 10 de Copas
• Dealer recebeu: J de Paus e [carta oculta]
• Mariah para com 20 pontos
• Dealer revela: 6 de Ouros
• Dealer tem 16 pontos
• Dealer comprou: 4 de Copas - pontuação: 20
• Dealer para com 20 pontos
• Resultado: Empate
```

## Rules implemented

- Ace scores 11 while the hand stays under 21, and drops to 1 when it would bust
- Dealer draws below 17 and stands at 17 or above
- A hand over 21 busts and loses immediately
- Equal scores are a push, not a win for either side

## What I would do differently

- **Splitting the deck from the shoe.** A real game deals from a shuffled shoe that
  persists between rounds; here the deck is rebuilt every round.
- **Making the interface optional.** The game logic prints directly to `cout`, so it can
  be played only in the terminal. Separating it would allow a graphical front end.
- **Using templates for the list**, the way `std::list<T>` does, instead of duplicating
  the structure for cards and strings.

---

**Author:** Mariah Bork · Computer Science, Univali
