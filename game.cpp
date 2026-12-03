#include "game.hpp"

Game::Game() : numPlayers(0), currentPlayerIndex(0), activeSuit(-1) {}

bool Game::setupGame(const std::string names[], int count) {
    if (count < 2 || count > 4) {
        return false;
    }

    numPlayers = count;
    currentPlayerIndex = 0;

    for (int i = 0; i < numPlayers; ++i) {
        players[i].setName(names[i]);
    }

    drawPile.fillStandardDeck();
    drawPile.shuffle();

    // Deal 5 initial cards to each player
    for (int c = 0; c < 5; ++c) {
        for (int p = 0; p < numPlayers; ++p) {
            players[p].getHand().addCard(drawPile.drawTopCard());
        }
    }

    for (int p = 0; p < numPlayers; ++p) {
        players[p].getHand().sortHand();
    }

    // Flip top card to start the discard pile
    Card starter = drawPile.drawTopCard();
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

Card Game::getTopDiscard() const {
    // Discard pile peekTopCard() is non-const in Deck.hpp, so copy-peek safely
    Deck tempCopy = discardPile;
    return tempCopy.peekTopCard();
}

int Game::getActiveSuit() const {
    return activeSuit;
}

int Game::getNumPlayers() const {
    return numPlayers;
}

void Game::reshuffleDiscardIntoDraw() {
    if (discardPile.getNumCards() <= 1) {
        return; // Nothing below the top card to reshuffle
    }

    Card topCard = discardPile.drawTopCard();
    while (!discardPile.isEmpty()) {
        drawPile.addCard(discardPile.drawTopCard());
    }
    discardPile.addCard(topCard);
    drawPile.shuffle();
}

bool Game::playTurn(int cardIndex, int declaredSuit) {
    Hand& currentHand = players[currentPlayerIndex].getHand();
    if (cardIndex < 0 || cardIndex >= currentHand.size()) {
        return false;
    }

    Card chosenCard = currentHand.getCard(cardIndex);
    Card topDiscard = getTopDiscard();

    // Validate against activeSuit (critical when previous card was an 8) or rank
    bool isLegalMove = chosenCard.isEight() ||
                       (chosenCard.getSuit() == activeSuit) ||
                       (chosenCard.getRank() == topDiscard.getRank());

    if (!isLegalMove) {
        return false;
    }

    // Validate declared suit BEFORE removing the card from the player's hand
    if (chosenCard.isEight()) {
        if (declaredSuit < 0 || declaredSuit > 3) {
            return false;
        }
        activeSuit = declaredSuit;
    } else {
        activeSuit = chosenCard.getSuit();
    }

    // Remove from hand and place onto discard pile
    currentHand.removeCard(cardIndex);
    discardPile.addCard(chosenCard);

    return true;
}

bool Game::drawCardForCurrentPlayer() {
    if (drawPile.isEmpty()) {
        reshuffleDiscardIntoDraw();
    }

    if (drawPile.isEmpty()) {
        return false; // Both draw and discard piles exhausted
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
bool Game::isCardPlayable(const Card& card) const {
    Card topDiscard = getTopDiscard();
    return card.isEight() ||
           (card.getSuit() == activeSuit) ||
           (card.getRank() == topDiscard.getRank());
}