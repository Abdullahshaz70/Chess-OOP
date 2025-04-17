#include "Queen.h"

Queen::Queen(Color c) : Piece(c, (c == WHITE ? 'Q' : 'q')), Rook(c), Bishop(c) {}


void Queen::draw() const  {
    cout << symbol;
}

bool Queen::isLegal(Board* board, int sr, int sc, int er, int ec)  {
    if (sr == er or sc == ec)
        return Rook::isLegal(board, sr, sc, er, ec);
    else if (abs(sr - er) == abs(sc - ec))
        return Bishop::isLegal(board, sr, sc, er, ec);
    return false;
}
