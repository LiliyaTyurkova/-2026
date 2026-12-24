#include "Bishop.h"
#include "Board.h"

bool Bishop::canMove(int endRow, int endCol, const Board& board) const {

    int dx = std::abs(endRow - pos.row);
    int dy = std::abs(endCol - pos.col);

    if (dx != dy) {
        return false;
    }

    return board.isPathClear(pos.row, pos.col, endRow, endCol);
}

std::string Bishop::getSymbol() const {
    return color == "white" ? "B" : "b";
}

std::unique_ptr<Piece> Bishop::clone() const {
    return std::make_unique<Bishop>(*this);
}