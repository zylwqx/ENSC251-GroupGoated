#ifndef GAME_HPP
#define GAME_HPP

#include <string>
#include "deck.hpp"
#include "player.hpp"
#include "card.hpp"

class Game {
private:
    Deck drawPile; // face down pile to draw from
    Deck discardPile; // face up pile to play cards on
    
    Player players[4]; // store up to 4 players
    int numPlayers; // actual number of players (so not all 4 need to be used)
    
    int currentPlayerIndex; // index of turns (0 = p1, 1 = p2, etc.)
    int activeSuit; // tracks current active suit (0 = clubs, 1 = diamonds, 2 = hearts, 3 = spades)

    void reshuffleDiscardIntoDraw(); // recycles discard pile back into draw pile

public:
    Game();
    bool setupGame(const std::string names[], int count); // initializes players, deck, and starter card
    Player& getCurrentPlayer();
    const Player& getCurrentPlayer() const;
    
    Card getTopDiscard() const;
    
    int getActiveSuit() const;
    int getNumPlayers() const;
    bool playTurn(int cardIndex, int declaredSuit = -1); // validates and executes a card play
    bool drawCardForCurrentPlayer(); // draws top card for active player
    void nextTurn();
    bool isGameOver() const;
    const Player* getWinner() const;
    bool isCardPlayable(const Card& card) const; // checks if card matches active suit, rank, or is an 8
};

#endif