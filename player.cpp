#include "player.hpp"

Player::Player() : name("Player") {}

Player::Player(const std::string& playerName) : name(playerName) {}

void Player::setName(const std::string& playerName) {
    name = playerName;
}

const std::string& Player::getName() const {
    return name;
}

Hand& Player::getHand() {
    return hand;
}

const Hand& Player::getHand() const {
    return hand;
}