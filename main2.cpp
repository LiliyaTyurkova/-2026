#include <iostream>
#include <string>
#include <windows.h>

#include "Board.h"
#include "GameState.h"
#include "GameHistory.h"
#include "UndoRedo.h"

#include "Stack2.h"
#include "myvector.h"

using namespace std;

int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Board board;

    bool whiteTurn = true;

    GameHistory gamehistory(board, whiteTurn);

    Stack2<GameState, Vector<GameState>> undoStack;
    Stack2<GameState, Vector<GameState>> redoStack;

    string start, end;

    cout << "       CHESS GAME\n";

    cout << "Example: e2 e4\n";
    cout << "Commands: undo, redo, back, forward, history, exit\n\n";

    while (true) {

        board.print();

        string currentPlayer = whiteTurn ? "white" : "black";

        cout << (whiteTurn ? "White" : "Black") << " move: ";

        cin >> start;

        if (!cin) {
            break;
        }

        if (start == "exit") {
            break;
        }

        if (start == "undo") {
            UndoMove(board, whiteTurn, undoStack, redoStack);
            continue;
        }

        if (start == "redo") {
            redoMove(board, whiteTurn, undoStack, redoStack);
            continue;
        }

        if (start == "back") {
            if (gamehistory.goBack(board, whiteTurn)) {
                undoStack.clear();
                redoStack.clear();
            }
            continue;
        }

        if (start == "forward") {
            if (gamehistory.goForward(board, whiteTurn)) {
                undoStack.clear();
                redoStack.clear();
            }
            continue;
        }

        if (start == "history") {
            gamehistory.printHistory();
            continue;
        }

        cin >> end;

        if (!cin) {
            break;
        }

        if (start.length() != 2 || end.length() != 2) {
            cout << "Введите координаты, например e2 e4\n";
            continue;
        }

        char startColChar = tolower(start[0]);
        char endColChar = tolower(end[0]);

        if (startColChar < 'a' || startColChar > 'h' ||
            endColChar < 'a' || endColChar > 'h' ||
            start[1] < '1' || start[1] > '8' ||
            end[1] < '1' || end[1] > '8') {

            cout << "Некорректные координаты!\n";
            continue;
        }

        int startCol = startColChar - 'a';
        int endCol = endColChar - 'a';

        int startRow = 8 - (start[1] - '0');
        int endRow = 8 - (end[1] - '0');

        GameState previous(board, whiteTurn);

        if (board.movePiece(startRow, startCol, endRow, endCol, currentPlayer)) {
            undoStack.clear();
            redoStack.clear();

            undoStack.push(previous);

            whiteTurn = !whiteTurn;

            gamehistory.saveState(board, whiteTurn);
        }
    }

    cout << "Игра завершена!\n";

    return 0;
}