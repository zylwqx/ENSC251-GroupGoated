#include "card.hpp"
#include <string>

Card::Card(int newRank, int newSuit) : rank(newRank), suit(newSuit) {}

int Card::getRank() const {
    return rank;
}

int Card::getSuit() const {
    return suit;
}

// checks if rank (1-13) and suit (0-3) are within standard deck bounds
bool Card::isValid() const {
    return (rank >= 1 && rank <= 13) && (suit >= 0 && suit <= 3);
}

bool Card::isEight() const {
    return rank == 8;
}

// playable if card is a wild 8, or matches rank/suit of target card
bool Card::matches(const Card& other) const {
    return isEight() || (rank == other.rank) || (suit == other.suit);
}

// converts numeric suit index (0-3) to readable string
std::string Card::suitName(int suit) {
    switch (suit) {
        case 0: return "Clubs";
        case 1: return "Diamonds";
        case 2: return "Hearts";
        case 3: return "Spades";
        default: return "Unknown";
    }
}

bool Card::operator==(const Card& other) const {
    return rank == other.rank && suit == other.suit;
}

bool Card::operator!=(const Card& other) const {
    return !(*this == other);
}

// formats card output stream (e.g., "Ace of Spades")
std::ostream& operator<<(std::ostream& out, const Card& c) {
    std::string rankStr;
    switch (c.rank) {
        case 1:  rankStr = "Ace"; break;
        case 11: rankStr = "Jack"; break;
        case 12: rankStr = "Queen"; break;
        case 13: rankStr = "King"; break;
        default: rankStr = std::to_string(c.rank); break;
    }
    out << rankStr << " of " << Card::suitName(c.suit);
    return out;
}