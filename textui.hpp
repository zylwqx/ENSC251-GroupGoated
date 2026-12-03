#ifndef TEXTUI_HPP
#define TEXTUI_HPP

#include <string>
#include "game.hpp"
#include "player.hpp"
#include "hand.hpp"
#include "card.hpp"

class TextUI {
public:
    void displayHeader() const;
    void displayTableState(const Game& game) const;
    void displayHand(const Game& game) const;

    // Prompts for 2-4 players, fills names array, and returns player count
    int promptPlayerSetup(std::string names[]) const;

    int promptPlayerAction(const Player& player) const; // number based card choice (0 to draw, 1 to play card 1, etc.)

    int promptSuitSelection() const; // pick suit when 8 is played

    void promptNextPlayerTurn(const std::string& nextPlayerName) const; // "pass to next" player screen

    void showMessage(const std::string& message) const;
    void clearScreen() const;
};

#endif