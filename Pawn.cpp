#include "Pawn.h"
#include "Board.h"

bool Pawn::canMove(
    int endRow,
    int endCol,
    const Board& board
) const {

    int direction = (color == "white") ? -1 : 1;
    int startRow = (color == "white") ? 6 : 1;

    int dx = endRow - pos.row;
    int dy = endCol - pos.col;

    const Piece* target =
        board.getPieceAt(endRow, endCol);

    // Движение вперед
    if (dy == 0 && dx == direction && !target) {
        return true;
    }

    // Первый ход на две клетки
    if (dy == 0 &&
        pos.row == startRow &&
        dx == 2 * direction &&
        !target) {

        return board.isPathClear(pos.row, pos.col, endRow, endCol);
    }

    // Взятие по диагонали
    if (abs(dy) == 1 &&
        dx == direction &&
        target != nullptr &&
        target->getColor() != color) {

        return true;
    }

    return false;
}

std::string Pawn::getSymbol() const {
    return color == "white" ? "P" : "p";
}

std::unique_ptr<Piece> Pawn::clone() const {
    return std::make_unique<Pawn>(*this);
}

bool Pawn::attacksSquare(int row, int col, const Board& board) const {

    int direction = (color == "white") ? -1 : 1;

    return row == pos.row + direction && abs(col - pos.col) == 1;
}