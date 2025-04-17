#include "Rook.h"


Rook::Rook(Color c) : Piece(c, (c == WHITE ? 'R' : 'r')) {}


void Rook::draw() const  {
    cout << symbol;
}

bool Rook::isLegal(Board* board, int sr, int sc, int er, int ec)  {
    if (!board->isInside(er, ec)) return false;

    if (sr == er) {
        return board->isPathClearHorizontal(sr, sc, er, ec) and
            (board->isEmpty(er, ec) or board->getPiece(er, ec)->getColor() != color);
    }
    else if (sc == ec) {
        return board->isPathClearVertical(sr, sc, er, ec) and
            (board->isEmpty(er, ec) or board->getPiece(er, ec)->getColor() != color);
    }
    return false;
}