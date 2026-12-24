#include "UndoRedo.h"

using namespace std;

void UndoMove(
    Board& board,
    bool& whiteTurn,
    Stack2<GameState, Vector<GameState>>& undoStack,
    Stack2<GameState, Vector<GameState>>& redoStack
) {

    if (undoStack.is_Empty()) {
        cout << "Нельзя отменить ход!\n";
        return;
    }

    redoStack.push(GameState(board, whiteTurn));

    GameState previous = undoStack.pop();

    board = previous.board;
    whiteTurn = previous.whiteTurn;

    cout << "Ход отменен\n";
}

void redoMove(
    Board& board,
    bool& whiteTurn,
    Stack2<GameState, Vector<GameState>>& undoStack,
    Stack2<GameState, Vector<GameState>>& redoStack
) {

    if (redoStack.is_Empty()) {
        cout << "Нельзя вернуть ход\n";
        return;
    }

    undoStack.push(GameState(board, whiteTurn));

    GameState next = redoStack.pop();

    board = next.board;
    whiteTurn = next.whiteTurn;

    cout << "Ход возвращен\n";
}