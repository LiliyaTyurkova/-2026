#pragma once

#include <iostream>
#include "GameState.h"
#include "Stack2.h"
#include "myvector.h"

void UndoMove(
    Board& board,
    bool& whiteTurn,
    Stack2<GameState, Vector<GameState>>& undoStack,
    Stack2<GameState, Vector<GameState>>& redoStack
);

void redoMove(
    Board& board,
    bool& whiteTurn,
    Stack2<GameState, Vector<GameState>>& undoStack,
    Stack2<GameState, Vector<GameState>>& redoStack
);