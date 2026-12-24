#pragma once

#include <string>
#include <memory>
#include "Position.h"

class Board;

class Piece {
protected:
    int id;
    std::string color;
    Position pos;

public:
    Piece(int id, std::string color, Position pos);
    virtual ~Piece() = default;

    int getID() const;
    std::string getColor() const;
    Position getPosition() const;

    void setPosition(Position newPos);

    virtual bool canMove(int endRow, int endCol, const Board& board) const = 0;

    virtual std::string getSymbol() const = 0;

    virtual std::unique_ptr<Piece> clone() const = 0;

    virtual bool attacksSquare(int row, int col, const Board& board) const;
};