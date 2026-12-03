#include "game.hpp"
#include "textui.hpp"
#include <iostream>

int main() {
    Game game;
    TextUI ui;

    ui.displayHeader();

    // prompt player count (2-4) and names, then initialize game state
    std::string playerNames[4];
    int numPlayers = ui.promptPlayerSetup(playerNames);

    if (!game.setupGame(playerNames, numPlayers)) {
        ui.showMessage("Failed to initialize game.");
        return 1;
    }

    ui.clearScreen();

    // main turn loop until a player empties their hand
    while (!game.isGameOver()) {
        Player& current = game.getCurrentPlayer();
        ui.displayHeader();
        ui.displayTableState(game);
        ui.displayHand(game);

        int choice = ui.promptPlayerAction(current);

        // -2 sentinel code indicates user typed QUIT
        if (choice == -2) {
            ui.showMessage("Game ended");
            return 0;
        }

        if (choice == 0) {
            // draw a card from draw pile (or reshuffled discard pile)
            if (game.drawCardForCurrentPlayer()) {
                ui.showMessage(current.getName() + " drew a card.");
            } else {
                ui.showMessage("No cards left to draw! Skipping turn.");
            }
        } else if (choice >= 1 && choice <= current.getHand().size()) {
            // translate 1-based user input to 0-based hand index
            int cardIndex = choice - 1;
            Card selected = current.getHand().getCard(cardIndex);

            // prompt for new active suit if playing a wild 8
            int declaredSuit = -1;
            if (selected.isEight()) {
                declaredSuit = ui.promptSuitSelection();
                if (declaredSuit == -2) {
                    ui.showMessage("Game ended");
                    return 0;
                }
            }

            if (!game.playTurn(cardIndex, declaredSuit)) {
                ui.showMessage("Illegal move! Card be " +
                               Card::suitName(game.getActiveSuit()) +
                               ", rank, or be an 8.");
                continue;
            }

            ui.showMessage(current.getName() + " played " +
                           std::to_string(selected.getRank()) + " of " +
                           Card::suitName(selected.getSuit()) + ".");
        } else {
            ui.showMessage("Invalid input.");
            continue;
        }

        // advance turn and run pass-and-play screen buffer if game continues
        if (!game.isGameOver()) {
            game.nextTurn();
            ui.promptNextPlayerTurn(game.getCurrentPlayer().getName());
        }
    }

    const Player* winner = game.getWinner();
    ui.displayHeader();
    if (winner != nullptr) {
        std::cout << "\n" << winner->getName() << " WINS THE GAME!\n";
    }

    return 0;
}