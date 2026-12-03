#ifndef TEXTUI_HPP
#define TEXTUI_HPP

#include <string>
#include "game.hpp"
#include "player.hpp"
#include "hand.hpp"
#include "card.hpp"

class TextUI {
private:
    std::string getRankSymbol(int rank) const;
    std::string getSuitSymbol(int suit) const;
    void displaySingleCard(const Card& card) const;

public:
    void displayHeader() const;
    void displayTableState(const Game& game) const;
    void displayHand(const Game& game) const;

    int promptPlayerSetup(std::string names[]) const;
    int promptPlayerAction(const Player& player) const;
    int promptSuitSelection() const;
    void promptNextPlayerTurn(const std::string& nextPlayerName) const;

    void showMessage(const std::string& message) const;
    void clearScreen() const;
};

#endif