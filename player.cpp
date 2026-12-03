#include "player.hpp"

Player::Player() : name("Player") {}

Player::Player(const std::string& playerName) : name(playerName) {}

void Player::setName(const std::string& playerName) {
    name = playerName;
}

const std::string& Player::getName() const {
    return name;
}

// returns modifiable reference to player's hand for adding/removing cards
Hand& Player::getHand() {
    return hand;
}

// returns read-only reference to player's hand for display/rule checks
const Hand& Player::getHand() const {
    return hand;
}