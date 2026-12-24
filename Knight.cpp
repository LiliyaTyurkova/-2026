#include "Knight.h"

bool Knight::canMove(int endRow, int endCol, const Board& board) const {

    int dx = std::abs(endRow - pos.row);
    int dy = std::abs(endCol - pos.col);

    return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
}

std::string Knight::getSymbol() const {
    return color == "white" ? "N" : "n";
}

std::unique_ptr<Piece> Knight::clone() const {
    return std::make_unique<Knight>(*this);
}