#pragma once
#include "Piece.h"
#include<fstream>
class Board {
private:
    Piece* grid[8][8];
    bool highlight[8][8];
    



public:
    Board();
    ~Board();

    void play();


    void initialize();

    Piece* getPiece(int row, int col) const;
    void setPiece(int row, int col, Piece* piece);
    void movePiece(int sr, int sc, int er, int ec);
    void print() const;


    bool isInside(int row, int col) const;
    bool isEmpty(int row, int col) const;

    bool isPathClearHorizontal(int sr, int sc, int er, int ec) const;
    bool isPathClearVertical(int sr, int sc, int er, int ec) const;
    bool isPathClearDiagonal(int sr, int sc, int er, int ec)const;


    void clearHighlight();
    void computeHighlight(int sr, int sc);
    void printWithHighlight() const;

    void save(int turn);
    void load(int &turn);

    bool isInCheck(Color color);
    bool isSelfCheck(int sr, int sc, int er, int ec, Color color);

    bool hasLegalMove(Color color);

    void handlePawnPromotion(int row, int col);
    char promotePawn();

    void castling(int sr , int sc , int er , int ec);
};
