#pragma once
#include "Piece.h"
#include "Board.h"

class Bishop :virtual public Piece {
public:
    Bishop(Color c);

    void draw() const override;

    bool isLegal(Board* board, int sr, int sc, int er, int ec) override;
};

