#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include "hand.hpp"

class Player {
private:
    std::string name;
    Hand hand;

public:
    Player(); // Default constructor required for Player players[4] array
    Player(const std::string& playerName);

    void setName(const std::string& playerName);
    const std::string& getName() const;
    Hand& getHand();
    const Hand& getHand() const;
};

#endif