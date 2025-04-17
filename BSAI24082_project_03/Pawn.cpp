#include "Pawn.h"

Pawn::Pawn(Color c) : Piece(c, (c == WHITE ? 'P' : 'p')) {}

void Pawn::draw() const  {
    cout << symbol;
}

bool Pawn::isLegal(Board* board, int sr, int sc, int er, int ec)  {
    if (!board->isInside(er, ec)) return false;

    int direction = (color == WHITE) ? -1 : 1;
    int startRow = (color == WHITE) ? 6 : 1;

    Piece* target = board->getPiece(er, ec);


    if (sc == ec and er == sr + direction and board->isEmpty(er, ec)) 
        return true;
    


    if (sc == ec and sr == startRow and er == sr + 2 * direction and
        board->isEmpty(sr + direction, sc) and board->isEmpty(er, ec)) {
        return true;
    }

    if (abs(sc - ec) == 1 and er == sr + direction and target != nullptr and target->getColor() != color) {
        return true;
    }

    return false;
}