#include "game.hpp"
#include <stdexcept>

Game::Game() : numPlayers(0), currentPlayerIndex(0), activeSuit(0) {}

// recycles all cards except the top discard back into the draw pile and shuffles
void Game::reshuffleDiscardIntoDraw() {
    if (discardPile.getNumCards() <= 1) {
        return;
    }

    Card topCard = discardPile.drawTopCard();
    while (!discardPile.isEmpty()) {
        drawPile.addCard(discardPile.drawTopCard());
    }
    discardPile.addCard(topCard);
    drawPile.shuffle();
}

// validates player count, deals starting hands, and flips a non-8 starter card
bool Game::setupGame(const std::string names[], int count) {
    if (count < 2 || count > 4) {
        return false;
    }

    numPlayers = count;
    currentPlayerIndex = 0;

    // fillStandardDeck() clears drawPile internally before adding 52 cards
    drawPile.fillStandardDeck();
    drawPile.shuffle();

    // drain any existing cards from discardPile
    while (!discardPile.isEmpty()) {
        discardPile.drawTopCard();
    }

    int cardsPerPlayer = (numPlayers == 2) ? 7 : 5;

    for (int i = 0; i < numPlayers; ++i) {
        players[i].setName(names[i]);
        while (!players[i].getHand().isEmpty()) {
            players[i].getHand().removeCard(0);
        }
        for (int c = 0; c < cardsPerPlayer; ++c) {
            players[i].getHand().addCard(drawPile.drawTopCard());
        }
        players[i].getHand().sortHand();
    }

    // draw until a non-8 card is flipped to start the discard pile
    Card starter = drawPile.drawTopCard();
    while (starter.isEight()) {
        drawPile.addCard(starter);
        drawPile.shuffle();
        starter = drawPile.drawTopCard();
    }

    discardPile.addCard(starter);
    activeSuit = starter.getSuit();
    return true;
}

Player& Game::getCurrentPlayer() {
    return players[currentPlayerIndex];
}

const Player& Game::getCurrentPlayer() const {
    return players[currentPlayerIndex];
}

// returns top discard card (const_cast used since Deck::peekTopCard is non-const)
Card Game::getTopDiscard() const {
    return const_cast<Deck&>(discardPile).peekTopCard();
}

int Game::getActiveSuit() const {
    return activeSuit;
}

int Game::getNumPlayers() const {
    return numPlayers;
}

// checks if card is an 8 or matches the current active suit or top discard rank
bool Game::isCardPlayable(const Card& card) const {
    if (card.isEight()) {
        return true;
    }
    Card top = getTopDiscard();
    return (card.getSuit() == activeSuit) || (card.getRank() == top.getRank());
}

// validates move, removes card from hand, updates discard pile and active suit
bool Game::playTurn(int cardIndex, int declaredSuit) {
    Hand& currentHand = players[currentPlayerIndex].getHand();
    if (cardIndex < 0 || cardIndex >= currentHand.size()) {
        return false;
    }

    const Card& chosen = currentHand.getCard(cardIndex);
    if (!isCardPlayable(chosen)) {
        return false;
    }

    if (chosen.isEight()) {
        if (declaredSuit < 0 || declaredSuit > 3) {
            return false;
        }
        Card played = currentHand.removeCard(cardIndex);
        discardPile.addCard(played);
        activeSuit = declaredSuit;
    } else {
        Card played = currentHand.removeCard(cardIndex);
        discardPile.addCard(played);
        activeSuit = played.getSuit();
    }

    return true;
}

// draws one card into current player's hand, reshuffling discard pile if needed
bool Game::drawCardForCurrentPlayer() {
    if (drawPile.isEmpty()) {
        reshuffleDiscardIntoDraw();
    }
    if (drawPile.isEmpty()) {
        return false;
    }

    players[currentPlayerIndex].getHand().addCard(drawPile.drawTopCard());
    players[currentPlayerIndex].getHand().sortHand();
    return true;
}

void Game::nextTurn() {
    currentPlayerIndex = (currentPlayerIndex + 1) % numPlayers;
}

bool Game::isGameOver() const {
    for (int i = 0; i < numPlayers; ++i) {
        if (players[i].getHand().isEmpty()) {
            return true;
        }
    }
    return false;
}

const Player* Game::getWinner() const {
    for (int i = 0; i < numPlayers; ++i) {
        if (players[i].getHand().isEmpty()) {
            return &players[i];
        }
    }
    return nullptr;
}