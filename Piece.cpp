#include "Piece.h"

Piece::Piece(int id, std::string color, Position pos): id(id), color(color), pos(pos) {
}

int Piece::getID() const {
    return id;
}

std::string Piece::getColor() const {
    return color;
}

Position Piece::getPosition() const {
    return pos;
}

void Piece::setPosition(Position newPos) {
    pos = newPos;
}

bool Piece::attacksSquare(int row, int col, const Board& board) const {
    return canMove(row, col, board);
}