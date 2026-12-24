#include "Tests.h"
#include "Board.h"
#include "GameHistory.h"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

void testFullGame() {

    Board board;
    bool whiteTurn = true;

    GameHistory gamehistory(board, whiteTurn);

    string testGame = R"(
        e2 e4
        e7 e5
        g1 f3
        b8 c6
        f1 b5
        g8 f6
        e1 g1
        f6 e4
        d2 d4
        f8 e7
        d1 e2
        e4 d6
        b5 c6
        b7 c6
        d4 e5
        d6 f5
    )";
}