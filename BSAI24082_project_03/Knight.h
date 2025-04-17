#pragma once

#include "Piece.h"
#include "Board.h"

class Knight : public Piece {
public:
    Knight(Color c);

    void draw() const override;
    bool isLegal(Board* board, int sr, int sc, int er, int ec) override;
};