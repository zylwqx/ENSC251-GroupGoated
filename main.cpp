#include "game.hpp"
#include "textui.hpp"
#include <iostream>

int main() {
    Game game;
    TextUI ui;

    ui.displayHeader();

    std::string playerNames[4];
    int numPlayers = ui.promptPlayerSetup(playerNames);

    if (!game.setupGame(playerNames, numPlayers)) {
        ui.showMessage("Failed to initialize game.");
        return 1;
    }

    ui.clearScreen();

    while (!game.isGameOver()) {
        Player& current = game.getCurrentPlayer();
        ui.displayHeader();
        ui.displayTableState(game);
        ui.displayHand(current.getHand());

        int choice = ui.promptPlayerAction(current);

        if (choice == 0) {
            if (game.drawCardForCurrentPlayer()) {
                ui.showMessage(current.getName() + " drew a card.");
            } else {
                ui.showMessage("No cards left to draw! Skipping turn.");
            }
        } else if (choice >= 1 && choice <= current.getHand().size()) {
            int cardIndex = choice - 1; // Convert 1-based UI number to 0-based index
            Card selected = current.getHand().getCard(cardIndex);

            int declaredSuit = -1;
            if (selected.isEight()) {
                declaredSuit = ui.promptSuitSelection();
            }

            if (!game.playTurn(cardIndex, declaredSuit)) {
                ui.showMessage("Illegal move! Card must match suit (" +
                               Card::suitName(game.getActiveSuit()) +
                               "), rank, or be an 8.");
                continue; // Retry same player's turn
            }

            ui.showMessage(current.getName() + " played " +
                           std::to_string(selected.getRank()) + " of " +
                           Card::suitName(selected.getSuit()) + ".");
        } else {
            ui.showMessage("Invalid input. Enter a number from the menu.");
            continue;
        }

        if (!game.isGameOver()) {
            game.nextTurn();
            ui.promptNextPlayerTurn(game.getCurrentPlayer().getName());
        }
    }

    const Player* winner = game.getWinner();
    ui.displayHeader();
    if (winner != nullptr) {
        std::cout << "\nCONGRATULATIONS! " << winner->getName() << " WINS THE GAME!\n";
    }

    return 0;
}