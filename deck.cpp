#include "deck.hpp"
#include <vector>
#include <algorithm>
#include <random>
#include <stdexcept>

Deck::Deck() : head(nullptr), numCards(0) {}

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

void Deck::fillStandardDeck() {
    clear();
    for (int suit = 0; suit < 4; ++suit) {
        for (int rank = 1; rank <= 13; ++rank) {
            addCard(Card(rank, suit));
        }
    }
}

void Deck::shuffle() {
    if (numCards <= 1) return;

    // Extract cards temporarily to randomize order cleanly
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

Card Deck::peekTopCard() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot peek at an empty deck.");
    }
    return head->card;
}

void Deck::addCard(Card c) {
    Node* newNode = new Node{c, head};
    head = newNode;
    numCards++;
}