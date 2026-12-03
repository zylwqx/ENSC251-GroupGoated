#include "hand.hpp"
#include <iostream>
#include <stdexcept>

Hand::Hand() : head(nullptr), numCards(0) {}

// deep copies linked list nodes from another Hand
Hand::Hand(const Hand& other) : head(nullptr), numCards(0) {
    CardNode* curr = other.head;
    while (curr != nullptr) {
        addCard(curr->card);
        curr = curr->next;
    }
}

Hand& Hand::operator=(const Hand& other) {
    if (this != &other) {
        clear();
        CardNode* curr = other.head;
        while (curr != nullptr) {
            addCard(curr->card);
            curr = curr->next;
        }
    }
    return *this;
}

Hand::~Hand() {
    clear();
}

void Hand::clear() {
    while (head != nullptr) {
        CardNode* temp = head;
        head = head->next;
        delete temp;
    }
    numCards = 0;
}

// appends a new card node to the end of the hand
void Hand::addCard(const Card& c) {
    CardNode* newNode = new CardNode(c);
    if (head == nullptr) {
        head = newNode;
    } else {
        CardNode* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
    numCards++;
}

// unlinks and deletes the node at index, returning its card
Card Hand::removeCard(int index) {
    if (index < 0 || index >= numCards) {
        throw std::out_of_range("Hand index out of bounds.");
    }

    CardNode* toDelete = nullptr;
    if (index == 0) {
        toDelete = head;
        head = head->next;
    } else {
        CardNode* prev = head;
        for (int i = 0; i < index - 1; ++i) {
            prev = prev->next;
        }
        toDelete = prev->next;
        prev->next = toDelete->next;
    }

    Card removedCard = toDelete->card;
    delete toDelete;
    numCards--;
    return removedCard;
}

// traverses linked list to return card at 0-based index
const Card& Hand::getCard(int index) const {
    if (index < 0 || index >= numCards) {
        throw std::out_of_range("Hand index out of bounds.");
    }
    CardNode* curr = head;
    for (int i = 0; i < index; ++i) {
        curr = curr->next;
    }
    return curr->card;
}

int Hand::size() const {
    return numCards;
}

bool Hand::isEmpty() const {
    return numCards == 0;
}

// bubble sorts linked list card payloads by suit first, then rank
void Hand::sortHand() {
    if (numCards <= 1) return;

    bool swapped;
    do {
        swapped = false;
        CardNode* curr = head;
        while (curr->next != nullptr) {
            bool outOfOrder = (curr->card.getSuit() > curr->next->card.getSuit()) ||
                              (curr->card.getSuit() == curr->next->card.getSuit() &&
                               curr->card.getRank() > curr->next->card.getRank());
            if (outOfOrder) {
                Card temp = curr->card;
                curr->card = curr->next->card;
                curr->next->card = temp;
                swapped = true;
            }
            curr = curr->next;
        }
    } while (swapped);
}

void Hand::printHand() const {
    CardNode* curr = head;
    int index = 1;
    while (curr != nullptr) {
        std::cout << "  " << index++ << ". " << curr->card << "\n";
        curr = curr->next;
    }
}