#pragma once

#include <memory>
#include <string>
#include "Piece.h"

class Board {
private:
    std::unique_ptr<Piece> cells[8][8];

public:
    Board();

    Board(const Board& other);

    Board& operator=(const Board& other);

    bool isInside(int row, int col) const;

    const Piece* getPieceAt(int row, int col) const;

    bool isPathClear(int startRow, int startCol, int endRow, int endCol) const;

    void initialize();

    bool movePiece(int startRow, int startCol,
        int endRow, int endCol, const std::string& currentPlayer);

    void print() const;

    Position findKing(const std::string& color) const;

    bool isSquareAttacked(int row, int col, const std::string& byColor) const;

    bool isKingInCheck(const std::string& color) const;
};