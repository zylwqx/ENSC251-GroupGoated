#include "deck.hpp"
#include <vector>
#include <algorithm>
#include <random>
#include <stdexcept>

Deck::Deck() : head(nullptr), numCards(0) {}

// deep copies linked list nodes while preserving top-to-bottom order
Deck::Deck(const Deck& other) : head(nullptr), numCards(0) {
    Node* curr = other.head;
    Node* tail = nullptr;
    while (curr != nullptr) {
        Node* newNode = new Node{curr->card, nullptr};
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        numCards++;
        curr = curr->next;
    }
}

Deck& Deck::operator=(const Deck& other) {
    if (this != &other) {
        clear();
        Node* curr = other.head;
        Node* tail = nullptr;
        while (curr != nullptr) {
            Node* newNode = new Node{curr->card, nullptr};
            if (head == nullptr) {
                head = newNode;
                tail = newNode;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
            numCards++;
            curr = curr->next;
        }
    }
    return *this;
}

Deck::~Deck() {
    clear();
}

// frees all dynamically allocated card nodes in the deck
void Deck::clear() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    numCards = 0;
}

int Deck::getNumCards() const {
    return numCards;
}

bool Deck::isEmpty() const {
    return numCards == 0;
}

// populates deck with all 52 standard playing cards (4 suits x 13 ranks)
void Deck::fillStandardDeck() {
    clear();
    for (int suit = 0; suit < 4; ++suit) {
        for (int rank = 1; rank <= 13; ++rank) {
            addCard(Card(rank, suit));
        }
    }
}

// transfers cards to a temporary buffer, randomizes order, and rebuilds the list
void Deck::shuffle() {
    if (numCards <= 1) return;

    std::vector<Card> tempCards;
    tempCards.reserve(numCards);
    while (!isEmpty()) {
        tempCards.push_back(drawTopCard());
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(tempCards.begin(), tempCards.end(), gen);

    for (const Card& c : tempCards) {
        addCard(c);
    }
}

// pops and returns the top card node from the head of the linked list
Card Deck::drawTopCard() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot draw from an empty deck.");
    }
    Node* temp = head;
    Card topCard = temp->card;
    head = head->next;
    delete temp;
    numCards--;
    return topCard;
}

// returns the top card without removing it from the deck
Card Deck::peekTopCard() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot peek at an empty deck.");
    }
    return head->card;
}

// pushes a card onto the top (head) of the linked list
void Deck::addCard(Card c) {
    Node* newNode = new Node{c, head};
    head = newNode;
    numCards++;
}