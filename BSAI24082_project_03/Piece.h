#pragma once
#include"utility.h"
#include<iostream>
using namespace std;

class Board; 

class Piece {
protected:
    Color color;
    char symbol;

    bool hasMoved = false;

public:
    Piece(Color c, char s);
    virtual ~Piece();

    Color getColor() const;
    char getSymbol() const;

    bool gethasMoved();
    void sethasMoved(bool n);

    virtual void draw() const = 0;
    virtual bool isLegal(Board* board, int sr, int sc, int er, int ec) = 0;
};
