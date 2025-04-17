#pragma once
#include "Rook.h"
#include "Bishop.h"

class Queen : public Rook, public Bishop {
public:
    Queen(Color c);

    void draw() const override;

    bool isLegal(Board* board, int sr, int sc, int er, int ec) override;
};