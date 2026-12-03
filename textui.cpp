#include "textui.hpp"
#include <iostream>
#include <limits>

void TextUI::displayHeader() const {
    std::cout << "========================================\n";
    std::cout << "              CRAZY EIGHTS              \n";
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
    std::string input;
    std::cout << "\nSelect card number (1-" << player.getHand().size()
              << ") to play, 0 to draw a card: ";

    if (!(std::cin >> input)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }

    if (input == "QUIT" || input == "quit") {
        return -2;
    }

    try {
        size_t pos = 0;
        int choice = std::stoi(input, &pos);
        if (pos != input.length()) {
            return -1;
        }
        return choice;
    } catch (...) {
        return -1;
    }
}

int TextUI::promptSuitSelection() const {
    while (true) {
        std::string input;
        std::cout << "\n8! Pick a new suit:\n"
                  << "  0. Clubs\n"
                  << "  1. Diamonds\n"
                  << "  2. Hearts\n"
                  << "  3. Spades\n"
                  << "Choice (0-3): ";

        if (!(std::cin >> input)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (input == "QUIT" || input == "quit") {
            return -2;
        }

        try {
            size_t pos = 0;
            int suit = std::stoi(input, &pos);
            if (pos == input.length() && suit >= 0 && suit <= 3) {
                return suit;
            }
        } catch (...) {
        }
    }
}

void TextUI::promptNextPlayerTurn(const std::string& nextPlayerName) const {
    std::cout << "\nPress Enter to end your turn.";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();

    clearScreen();

    std::cout << "  Pass the laptop to " << nextPlayerName << "!\n";
    std::cout << "  Only press Enter if you are " << nextPlayerName << " to view hands.\n";
    std::cin.get();

    clearScreen();
}

void TextUI::showMessage(const std::string& message) const {
    std::cout << ">> " << message << "\n";
}

void TextUI::clearScreen() const {
    std::cout << std::string(40, '\n');
}