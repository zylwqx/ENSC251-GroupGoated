#ifndef TEXTUI_HPP
#define TEXTUI_HPP

#include <string>
#include "game.hpp"
#include "player.hpp"
#include "hand.hpp"
#include "card.hpp"

class TextUI {
private:
    std::string getRankSymbol(int rank) const; // converts rank (1-13) to display char (A, 2-10, J, Q, K)
    std::string getSuitSymbol(int suit) const; // converts suit (0-3) to Unicode suit symbol
    void displaySingleCard(const Card& card) const; // renders ASCII art box for a single card

public:
    void displayHeader() const;
    void displayTableState(const Game& game) const; // displays active suit and top discard ASCII card
    void displayHand(const Game& game) const; // renders current player's hand side-by-side with playable tags

    int promptPlayerSetup(std::string names[]) const; // prompts player count (2-4) and unique player names
    int promptPlayerAction(const Player& player) const; // reads card index (1-N), draw (0), or QUIT (-2)
    int promptSuitSelection() const; // prompts new suit choice (0-3) after playing an 8
    void promptNextPlayerTurn(const std::string& nextPlayerName) const; // two-step screen-clear buffer for pass-and-play

    void showMessage(const std::string& message) const;
    void clearScreen() const; // clears terminal viewport and scrollback buffer
};

#endif