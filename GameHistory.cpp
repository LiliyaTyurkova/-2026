#include "GameHistory.h"
#include <iostream>

using namespace std;

GameHistory::GameHistory(const Board& board, bool whiteTurn) {
    history.push_back(GameState(board, whiteTurn));
    currentindex = 0;
}

void GameHistory::saveState(const Board& board, bool whiteTurn) {

    while (history.get_size() > currentindex + 1) {
        history.pop_back();
    }

    history.push_back(GameState(board, whiteTurn));

    currentindex = history.get_size() - 1;
}

bool GameHistory::goBack(Board& board, bool& whiteTurn) {

    if (currentindex <= 0) {
        cout << "Партия только началась\n";
        return false;
    }

    currentindex--;

    board = history[currentindex].board;
    whiteTurn = history[currentindex].whiteTurn;

    return true;
}

bool GameHistory::goForward(Board& board, bool& whiteTurn) {

    if (currentindex >= history.get_size() - 1) {
        cout << "Это конец партии\n";
        return false;
    }

    currentindex++;

    board = history[currentindex].board;
    whiteTurn = history[currentindex].whiteTurn;

    return true;
}

void GameHistory::printHistory() const {
    cout << "\n     ИСТОРИЯ ПАРТИИ     \n";

    for (int i = 0; i < history.get_size(); i++) {
        cout << i << ". ";

        if (i == currentindex) {
            cout << " [текущая позиция]";
        }

        cout << (history[i].whiteTurn ? " Ход белых" : " Ход черных");
        cout << "\n";
    }

    cout << "\n";
}