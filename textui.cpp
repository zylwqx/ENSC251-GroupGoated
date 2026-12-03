#include "textui.hpp"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cstdlib>
#include <cctype>

std::string TextUI::getRankSymbol(int rank) const {
    switch (rank) {
        case 1:  return "A";
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        default: return std::to_string(rank);
    }
}

std::string TextUI::getSuitSymbol(int suit) const {
    switch (suit) {
        case 0: return "\u2663";
        case 1: return "\u2666";
        case 2: return "\u2665";
        case 3: return "\u2660";
        default: return "?";
    }
}

// renders ASCII art box for a single card
void TextUI::displaySingleCard(const Card& card) const {
    std::string r = getRankSymbol(card.getRank());
    std::string s = getSuitSymbol(card.getSuit());
    std::cout << "  +-----+\n";
    std::cout << "  |" << r  << "    |\n";
    std::cout << "  |  " << s << "  |\n";
    std::cout << "  |    " << r << "|\n";
    std::cout << "  +-----+\n";
}

void TextUI::displayHeader() const {
    std::cout << "========================================\n";
    std::cout << "              CRAZY EIGHTS              \n";
    std::cout << "========================================\n";
}

void TextUI::displayTableState(const Game& game) const {
    std::cout << "\n----------------------------------------\n";
    std::cout << "Active Suit  : " << Card::suitName(game.getActiveSuit()) << "\n";
    std::cout << "Top Discard  :\n";
    displaySingleCard(game.getTopDiscard());
    std::cout << "----------------------------------------\n";
}

// renders player's hand side-by-side in rows of 8 with indices and playable tags
void TextUI::displayHand(const Game& game) const {
    const Hand& hand = game.getCurrentPlayer().getHand();
    int count = hand.size();
    std::cout << game.getCurrentPlayer().getName() << "'s Hand (" << count << " cards):\n";

    const int cardsPerRow = 8;
    for (int start = 0; start < count; start += cardsPerRow) {
        int end = std::min(start + cardsPerRow, count);

        for (int i = start; i < end; ++i) {
            std::cout << "  +-----+";
        }
        std::cout << "\n";

        for (int i = start; i < end; ++i) {
            std::string r = getRankSymbol(hand.getCard(i).getRank());
            std::cout << "  |" << r << (r.length() == 2 ? "   |" : "    |");
        }
        std::cout << "\n";

        for (int i = start; i < end; ++i) {
            std::string s = getSuitSymbol(hand.getCard(i).getSuit());
            std::cout << "  |  " << s << "  |";
        }
        std::cout << "\n";

        for (int i = start; i < end; ++i) {
            std::string r = getRankSymbol(hand.getCard(i).getRank());
            std::cout << "  |" << (r.length() == 2 ? "   " : "    ") << r << "|";
        }
        std::cout << "\n";

        for (int i = start; i < end; ++i) {
            std::cout << "  +-----+";
        }
        std::cout << "\n";

        for (int i = start; i < end; ++i) {
            int num = i + 1;
            if (num < 10) {
                std::cout << "    [" << num << "]  ";
            } else {
                std::cout << "   [" << num << "]  ";
            }
        }
        std::cout << "\n";

        for (int i = start; i < end; ++i) {
            if (game.isCardPlayable(hand.getCard(i))) {
                std::cout << "   *PLAY*";
            } else {
                std::cout << "         ";
            }
        }
        std::cout << "\n\n";
    }
}

// prompts player count (2-4) and enforces unique, trimmed player names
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

    auto toLower = [](std::string s) {
        for (char& c : s) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return s;
    };

    auto trim = [](const std::string& s) {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return std::string("");
        size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    };

    for (int i = 0; i < count; ++i) {
        while (true) {
            std::cout << "Enter name for Player " << (i + 1) << ": ";
            std::string rawName;
            std::getline(std::cin, rawName);
            std::string cleaned = trim(rawName);

            if (cleaned.empty()) {
                cleaned = "Player " + std::to_string(i + 1);
            }

            bool duplicate = false;
            std::string candidateLower = toLower(cleaned);
            for (int j = 0; j < i; ++j) {
                if (toLower(names[j]) == candidateLower) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                std::cout << ">> Name \"" << cleaned << "\" is already taken. Please enter a unique name.\n";
            } else {
                names[i] = cleaned;
                break;
            }
        }
    }
    return count;
}

// parses card selection (1-N), draw (0), or QUIT (-2)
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

// prompts active suit declaration (0-3) after playing an 8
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

// two-step pass-and-play buffer screen to prevent peeking at hands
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

// wipes terminal viewport and scrollback buffer
void TextUI::clearScreen() const {
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
    std::system("clear");
}