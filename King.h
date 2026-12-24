#pragma once

#include "Piece.h"

class King : public Piece {
private:
    bool hasMoved = false;

public:
    using Piece::Piece;

    bool getHasMoved() const;

    void markMoved();

    bool canMove(int endRow, int endCol, const Board& board) const override;

    std::string getSymbol() const override;

    std::unique_ptr<Piece> clone() const override;
};