#include "textui.hpp"
#include <iostream>
#include <limits>

void TextUI::displayHeader() const {
    std::cout << "========================================\n";
    std::cout << "           CRAZY EIGHTS (2-4P)          \n";
    std::cout << "========================================\n";
}

void TextUI::displayTableState(const Game& game) const {
    std::cout << "\n----------------------------------------\n";
    std::cout << "Current Turn : " << game.getCurrentPlayer().getName() << "\n";
    std::cout << "Top Discard  : " << game.getTopDiscard() << "\n";
    std::cout << "Active Suit  : " << Card::suitName(game.getActiveSuit()) << "\n";
    std::cout << "----------------------------------------\n";
}

void TextUI::displayHand(const Game& game) const {
    const Hand& hand = game.getCurrentPlayer().getHand();
    std::cout << "Your Hand (" << hand.size() << " cards):\n";

    for (int i = 0; i < hand.size(); ++i) {
        const Card& currentCard = hand.getCard(i);
        std::cout << "  " << (i + 1) << ". " << currentCard;

        if (game.isCardPlayable(currentCard)) {
            std::cout << "  [PLAYABLE]";
        }
        std::cout << "\n";
    }
}

int TextUI::promptPlayerSetup(std::string names[]) const {
    int count = 0;
    while (count < 2 || count > 4) {
        std::cout << "Enter number of players (2-4): ";
        if (!(std::cin >> count)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            count = 0;
        }
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (int i = 0; i < count; ++i) {
        std::cout << "Enter name for Player " << (i + 1) << ": ";
        std::getline(std::cin, names[i]);
        if (names[i].empty()) {
            names[i] = "Player " + std::to_string(i + 1);
        }
    }
    return count;
}

int TextUI::promptPlayerAction(const Player& player) const {
    int choice;
    std::cout << "\nSelect card number (1-" << player.getHand().size()
              << ") to play, or 0 to draw a card: ";

    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    return choice;
}

int TextUI::promptSuitSelection() const {
    int suit = -1;
    while (suit < 0 || suit > 3) {
        std::cout << "\nYou played a Crazy 8! Declare a new suit:\n"
                  << "  0. Clubs\n"
                  << "  1. Diamonds\n"
                  << "  2. Hearts\n"
                  << "  3. Spades\n"
                  << "Choice (0-3): ";
        if (!(std::cin >> suit)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            suit = -1;
        }
    }
    return suit;
}

void TextUI::promptNextPlayerTurn(const std::string& nextPlayerName) const {
    std::cout << "\nPass the device to " << nextPlayerName << " and press Enter...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
    clearScreen();
}

void TextUI::showMessage(const std::string& message) const {
    std::cout << ">> " << message << "\n";
}

void TextUI::clearScreen() const {
    // Prints spacing to hide previous player's hand cleanly across Windows/Linux/macOS
    std::cout << std::string(40, '\n');
}