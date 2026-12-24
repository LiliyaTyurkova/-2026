#pragma once

#include "Board.h"

struct GameState {
    Board board;
    bool whiteTurn;

    GameState() : board(), whiteTurn(true) {}

    GameState(const Board& b, bool turn): board(b), whiteTurn(turn) {}
};