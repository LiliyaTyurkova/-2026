#pragma once

#include "GameState.h"
#include "myvector.h"

class GameHistory {
private:
    Vector<GameState> history;
    int currentindex;

public:
    GameHistory(const Board& board, bool whiteTurn);

    void saveState(const Board& board, bool whiteTurn);

    bool goBack(Board& board, bool& whiteTurn);

    bool goForward(Board& board, bool& whiteTurn);

    void printHistory() const;
};