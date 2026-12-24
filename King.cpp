#include "King.h"
#include "Board.h"
#include "Rook.h"

bool King::getHasMoved() const {
    return hasMoved;
}

void King::markMoved() {
    hasMoved = true;
}

bool King::canMove(int endRow, int endCol, const Board& board) const {

    int dx = std::abs(endRow - pos.row);
    int dy = std::abs(endCol - pos.col);

    if (dx <= 1 && dy <= 1 && (dx != 0 || dy != 0)) {
        return true;
    }

    // мб рокировка
    if (dx != 0 || dy != 2 || hasMoved) {
        return false;
    }

    int homeRow = (color == "white") ? 7 : 0;

    if (pos.row != homeRow || pos.col != 4) {
        return false;
    }

    // король под шахом
    if (board.isSquareAttacked(pos.row, pos.col, color == "white" ? "black" : "white")) {
        return false;
    }

    int direction = (endCol > pos.col) ? 1 : -1;

    // клетки между королем и ладьей
    int rookCol = (direction == 1) ? 7 : 0;

    for (int col = pos.col + direction; col != rookCol; col += direction) {

        if (board.getPieceAt(pos.row, col) != nullptr) {
            return false;
        }
    }

    const Piece* rook = board.getPieceAt(homeRow, rookCol);

    if (rook == nullptr || rook->getColor() != color) {
        return false;
    }

    const Rook* castlingRook = dynamic_cast<const Rook*>(rook);

    if (castlingRook == nullptr || castlingRook->getHasMoved()) {
        return false;
    }

    // Проверяем клетки, через которые проходит король
    std::string enemy = (color == "white") ? "black" : "white";

    if (board.isSquareAttacked(pos.row, pos.col + direction, enemy) ||
        board.isSquareAttacked(pos.row, pos.col + 2 * direction, enemy)) {
        return false;
    }

    return true;
}

std::string King::getSymbol() const {
    return color == "white" ? "K" : "k";
}

std::unique_ptr<Piece> King::clone() const {
    return std::make_unique<King>(*this);
}