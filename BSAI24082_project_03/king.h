#pragma once
#include "Piece.h"
#include "Board.h"

class King : public Piece {
public:
    King(Color c);

    void draw() const override;
    bool isLegal(Board* board, int sr, int sc, int er, int ec) override;
};