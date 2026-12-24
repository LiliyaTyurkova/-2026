#pragma once

#include "Piece.h"

class Pawn : public Piece {
public:
    using Piece::Piece;

    bool canMove(int endRow, int endCol, const Board& board) const override;

    std::string getSymbol() const override;

    std::unique_ptr<Piece> clone() const override;

    bool attacksSquare(int row, int col, const Board& board) const override;
};