#ifndef GAME_HPP
#define GAME_HPP

#include <string>
#include "deck.hpp"
#include "player.hpp"
#include "card.hpp"

class Game {
private:
    Deck drawPile;
    Deck discardPile;
    Player players[4];
    int numPlayers;
    int currentPlayerIndex;
    int activeSuit;

    void reshuffleDiscardIntoDraw();

public:
    Game();
    bool setupGame(const std::string names[], int count);

    Player& getCurrentPlayer();
    const Player& getCurrentPlayer() const;
    Card getTopDiscard() const;
    int getActiveSuit() const;
    int getNumPlayers() const;

    bool playTurn(int cardIndex, int declaredSuit = -1);
    bool drawCardForCurrentPlayer();
    void nextTurn();

    bool isGameOver() const;
    const Player* getWinner() const;
};

#endif