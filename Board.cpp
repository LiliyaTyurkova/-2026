#include "Board.h"

#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include "Pawn.h"

#include <iostream>
#include <cmath>
#include <utility>
#include <windows.h>

using namespace std;

string getChessSymbol(const Piece* piece) {
    if (piece == nullptr) return " ";

    string symbol = piece->getSymbol();

    if (symbol == "K") return "♔";
    if (symbol == "Q") return "♕";
    if (symbol == "R") return "♖";
    if (symbol == "B") return "♗";
    if (symbol == "N") return "♘";
    if (symbol == "P") return "♙";

    if (symbol == "k") return "♚";
    if (symbol == "q") return "♛";
    if (symbol == "r") return "♜";
    if (symbol == "b") return "♝";
    if (symbol == "n") return "♞";
    if (symbol == "p") return "♟";

    return "?";
}

Board::Board() {
    initialize();
}

Board::Board(const Board& other) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (other.cells[i][j]) {
                cells[i][j] = other.cells[i][j]->clone();
            }
        }
    }
}

Board& Board::operator=(const Board& other) {
    if (this == &other) {
        return *this;
    }

    Board temp(other);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            cells[i][j].swap(temp.cells[i][j]);
        }
    }

    return *this;
}

bool Board::isInside(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

const Piece* Board::getPieceAt(int row, int col) const {
    if (!isInside(row, col)) {
        return nullptr;
    }

    return cells[row][col].get();
}

bool Board::isPathClear(int startRow, int startCol, int endRow, int endCol) const {

    int dx = endRow - startRow;
    int dy = endCol - startCol;

    int stepX = (dx > 0) ? 1 : (dx < 0 ? -1 : 0);
    int stepY = (dy > 0) ? 1 : (dy < 0 ? -1 : 0);

    int row = startRow + stepX;
    int col = startCol + stepY;

    while (row != endRow || col != endCol) {
        if (cells[row][col] != nullptr) {
            return false;
        }

        row += stepX;
        col += stepY;
    }

    return true;
}

//start
void Board::initialize() {

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            cells[i][j].reset();
        }
    }

    cells[0][0] = make_unique<Rook>(1, "black", Position{0, 0});
    cells[0][1] = make_unique<Knight>(2, "black", Position{0, 1});
    cells[0][2] = make_unique<Bishop>(3, "black", Position{0, 2});
    cells[0][3] = make_unique<Queen>(4, "black", Position{0, 3});
    cells[0][4] = make_unique<King>(5, "black", Position{0, 4});
    cells[0][5] = make_unique<Bishop>(6, "black", Position{0, 5});
    cells[0][6] = make_unique<Knight>(7, "black", Position{0, 6});
    cells[0][7] = make_unique<Rook>(8, "black", Position{0, 7});

    for (int i = 0; i < 8; i++) {
        cells[1][i] = make_unique<Pawn>(9 + i, "black", Position{1, i});
    }

    for (int i = 0; i < 8; i++) {
        cells[6][i] = make_unique<Pawn>(17 + i, "white", Position{6, i});
    }

    cells[7][0] = make_unique<Rook>(25, "white", Position{7, 0});
    cells[7][1] = make_unique<Knight>(26, "white", Position{7, 1});
    cells[7][2] = make_unique<Bishop>(27, "white", Position{7, 2});
    cells[7][3] = make_unique<Queen>(28, "white", Position{7, 3});
    cells[7][4] = make_unique<King>(29, "white", Position{7, 4});
    cells[7][5] = make_unique<Bishop>(30, "white", Position{7, 5});
    cells[7][6] = make_unique<Knight>(31, "white", Position{7, 6});
    cells[7][7] = make_unique<Rook>(32, "white", Position{7, 7});
}

Position Board::findKing(const string& color) const {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {

            const Piece* piece = cells[i][j].get();

            if (piece != nullptr &&
                piece->getColor() == color &&
                (piece->getSymbol() == "K" ||
                 piece->getSymbol() == "k")) {

                return Position{i, j};
            }
        }
    }

    return Position{-1, -1};
}

// Проверка атаки клетки
bool Board::isSquareAttacked(int row, int col, const string& byColor) const {

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {

            const Piece* piece = cells[i][j].get();

            if (piece == nullptr) {
                continue;
            }

            if (piece->getColor() != byColor) {
                continue;
            }

            if (piece->attacksSquare(row, col, *this)) {
                return true;
            }
        }
    }

    return false;
}

// шах
bool Board::isKingInCheck(const string& color) const {
    Position king = findKing(color);

    if (king.row == -1) {
        return false;
    }

    string enemyColor = (color == "white") ? "black" : "white";

    return isSquareAttacked(king.row, king.col, enemyColor);
}

// Перемещение фигуры
bool Board::movePiece(int startRow, int startCol,
    int endRow, int endCol, const string& currentPlayer) {

    if (!isInside(startRow, startCol) || !isInside(endRow, endCol)) {

        cout << "Ошибка: координаты вне доски!\n";
        return false;
    }

    if (startRow == endRow && startCol == endCol) {
        cout << "Ошибка: выбрана та же клетка!\n";
        return false;
    }

    if (!cells[startRow][startCol]) {
        cout << "Ошибка: на клетке нет фигуры!\n";
        return false;
    }

    Piece* piece = cells[startRow][startCol].get();

    if (piece->getColor() != currentPlayer) {
        cout << "Сейчас ход другого игрока!\n";
        return false;
    }

    const Piece* target = cells[endRow][endCol].get();

    if (target && target->getColor() == currentPlayer) {
        cout << "Нельзя брать свою фигуру!\n";
        return false;
    }

    if (target && (target->getSymbol() == "K" || target->getSymbol() == "k")) {
        cout << "Нельзя брать короля!\n";
        return false;
    }

    if (!piece->canMove(endRow, endCol, *this)) {
        cout << "Неправильный ход!\n";
        return false;
    }


    bool isCastling = dynamic_cast<King*>(piece) != nullptr && abs(endCol - startCol) == 2;

    Board testBoard(*this);

    // tmp board
    testBoard.cells[endRow][endCol] = move(testBoard.cells[startRow][startCol]);
    testBoard.cells[endRow][endCol]->setPosition(Position{endRow, endCol});

    if (isCastling) {
        int rookFrom = (endCol > startCol) ? 7 : 0;
        int rookTo = (endCol > startCol) ? endCol - 1 : endCol + 1;

        testBoard.cells[endRow][rookTo] =
            move(testBoard.cells[endRow][rookFrom]);

        testBoard.cells[endRow][rookTo]->setPosition(Position{endRow, rookTo});

        dynamic_cast<Rook*>(testBoard.cells[endRow][rookTo].get())->markMoved();
    }

    if (King* king = dynamic_cast<King*>(
        testBoard.cells[endRow][endCol].get())) {

        king->markMoved();
    }

    // безопасность своего короля
    if (testBoard.findKing(currentPlayer).row == -1) {
        cout << "Ошибка: король не найден!\n";
        return false;
    }

    if (testBoard.isKingInCheck(currentPlayer)) {
        cout << "Нельзя делать ход: ваш король останется под шахом!\n";
        return false;
    }

    // ход на настоящей доске
    if (Rook* rook = dynamic_cast<Rook*>(piece)) {
        rook->markMoved();
    }

    cells[endRow][endCol] = move(cells[startRow][startCol]);

    cells[endRow][endCol]->setPosition(Position{endRow, endCol});

    if (isCastling) {
        int rookFrom = (endCol > startCol) ? 7 : 0;
        int rookTo = (endCol > startCol) ? endCol - 1 : endCol + 1;

        cells[endRow][rookTo] = move(cells[endRow][rookFrom]);

        cells[endRow][rookTo]->setPosition(Position{endRow, rookTo});

        dynamic_cast<Rook*>(cells[endRow][rookTo].get())->markMoved();
    }

    if (King* king = dynamic_cast<King*>(cells[endRow][endCol].get())) {
        king->markMoved();
    }

    cout << "Ход выполнен!\n";

    return true;
}

void Board::print() const {

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(console, &info);

    WORD oldColor = info.wAttributes;

    // клетки
    WORD lightSquare =
        BACKGROUND_RED |
        BACKGROUND_GREEN |
        BACKGROUND_BLUE |
        BACKGROUND_INTENSITY;

    WORD darkSquare =
        BACKGROUND_GREEN |
        BACKGROUND_BLUE;

    // фигуры
    WORD whitePiece =
        FOREGROUND_RED |
        FOREGROUND_GREEN |
        FOREGROUND_BLUE;

    WORD blackPiece =
        FOREGROUND_RED |
        FOREGROUND_GREEN |
        FOREGROUND_INTENSITY;

    cout << "\n   a  b  c  d  e  f  g  h\n";

    for (int i = 0; i < 8; i++) {

        cout << "  ";

        for (int j = 0; j < 8; j++) {

            bool isLight = (i + j) % 2 == 0;

            WORD background = isLight ? lightSquare : darkSquare;

            const Piece* piece = cells[i][j].get();

            WORD foreground = whitePiece;

            if (piece != nullptr && piece->getColor() == "black") {
                foreground = blackPiece;
            }

            SetConsoleTextAttribute(console, background | foreground);

            string symbol = getChessSymbol(piece);

            cout << " " << symbol << " ";

            SetConsoleTextAttribute(console, oldColor);
        }

        cout << "  " << 8 - i << "\n";
    }

    SetConsoleTextAttribute(console, oldColor);

    cout << "   a  b  c  d  e  f  g  h\n\n";
}