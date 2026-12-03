#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include "hand.hpp"

class Player {
private:
    std::string name;
    Hand hand;

public:
    Player(); // default constructor required for Player players[4] array
    Player(const std::string& playerName);

    void setName(const std::string& playerName);
    const std::string& getName() const;
    Hand& getHand(); // returns modifiable hand for adding/removing cards
    const Hand& getHand() const; // returns read-only hand for display and rule checks
};

#endif