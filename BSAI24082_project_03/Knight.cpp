#include "Knight.h"

Knight::Knight(Color c) : Piece(c, (c == WHITE ? 'N' : 'n')) {}

void Knight::draw() const  {
    cout << symbol;
}

bool Knight::isLegal(Board* board, int sr, int sc, int er, int ec)  {
    if (!board->isInside(er, ec)) return false;

    int dr = abs(sr - er);
    int dc = abs(sc - ec);

    if ((dr == 2 and dc == 1) or (dr == 1 and dc == 2)) {
        Piece* target = board->getPiece(er, ec);
        return (target == nullptr or target->getColor() != color);
    }

    return false;
}