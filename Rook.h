#pragma once

#include "Piece.h"

class Rook : public Piece {
private:
    bool hasMoved = false;

public:
    using Piece::Piece;

    bool canMove(int endRow, int endCol, const Board& board) const override;

    std::string getSymbol() const override;

    std::unique_ptr<Piece> clone() const override;

    bool getHasMoved() const;

    void markMoved();
};