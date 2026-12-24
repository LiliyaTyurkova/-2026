#include "Queen.h"
#include "Board.h"

bool Queen::canMove(int endRow, int endCol, const Board& board) const {

    int dx = std::abs(endRow - pos.row);
    int dy = std::abs(endCol - pos.col);

    if (pos.row != endRow && pos.col != endCol && dx != dy) {
        return false;
    }

    return board.isPathClear(pos.row, pos.col, endRow, endCol);
}

std::string Queen::getSymbol() const {
    return color == "white" ? "Q" : "q";
}

std::unique_ptr<Piece> Queen::clone() const {
    return std::make_unique<Queen>(*this);
}