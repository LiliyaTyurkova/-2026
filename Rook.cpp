#include "Rook.h"
#include "Board.h"

bool Rook::canMove(int endRow, int endCol, const Board& board) const {

    if (pos.row != endRow && pos.col != endCol) {
        return false;
    }

    return board.isPathClear(pos.row, pos.col, endRow, endCol);
}

std::string Rook::getSymbol() const {
    return color == "white" ? "R" : "r";
}

std::unique_ptr<Piece> Rook::clone() const {
    return std::make_unique<Rook>(*this);
}

bool Rook::getHasMoved() const {
    return hasMoved;
}

void Rook::markMoved() {
    hasMoved = true;
}