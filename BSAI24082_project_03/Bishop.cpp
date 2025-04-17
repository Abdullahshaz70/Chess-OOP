#include "Bishop.h"


Bishop::Bishop(Color c) : Piece(c, (c == WHITE ? 'B' : 'b')) {}


void Bishop::draw() const {
    cout << symbol;
}

bool Bishop::isLegal(Board* board, int sr, int sc, int er, int ec)  {
    if (!board->isInside(er, ec)) return false;

    int dr = abs(er - sr);
    int dc = abs(ec - sc);
    if (dr == dc) {
        return board->isPathClearDiagonal(sr, sc, er, ec) &&
            (board->isEmpty(er, ec) || board->getPiece(er, ec)->getColor() != color);
    }

    return false;
}