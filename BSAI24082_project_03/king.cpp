#include "king.h"

King::King(Color c) : Piece(c, (c == WHITE ? 'K' : 'k')) {}

void King::draw() const  {
    cout << symbol;
}

bool King::isLegal(Board* board, int sr, int sc, int er, int ec)  {
    if (!board->isInside(er, ec)) return false;

    int dr = abs(sr - er);
    int dc = abs(sc - ec);

    if ((dr <= 1 and dc <= 1) and !(dr == 0 and dc == 0)) {
        Piece* target = board->getPiece(er, ec);
        return (target == nullptr or target->getColor() != color);
    }

   
    return false;
}