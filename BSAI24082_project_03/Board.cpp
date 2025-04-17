#include "Board.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include <iostream>
using namespace std;

Board::Board() {
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            grid[i][j] = nullptr;

    clearHighlight();
}

Board::~Board() {
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            delete grid[i][j];
}

Piece* Board::getPiece(int row, int col) const {
    return grid[row][col];
}

void Board::setPiece(int row, int col, Piece* piece) {
    grid[row][col] = piece;
}

void Board::movePiece(int sr, int sc, int er, int ec) {
    Piece* moved = grid[sr][sc];
    if (!moved) 
        return;

    delete grid[er][ec];

    grid[er][ec] = moved;
    grid[sr][sc] = nullptr;

    if (grid[er][ec]) 
        grid[er][ec]->sethasMoved(true);
  
    char symbol = moved->getSymbol();
    if ((symbol == 'P' and er == 0) or (symbol == 'p' and er == 7)) 
        handlePawnPromotion(er, ec); 
    
}

bool Board::isInside(int row, int col) const {
    return row >= 0 and row < 8 and col >= 0 and col < 8;
}

bool Board::isEmpty(int row, int col) const {
    return isInside(row, col) and grid[row][col] == nullptr;
}

bool Board::isPathClearHorizontal(int sr, int sc, int er, int ec) const {
    int step = (ec > sc) ? 1 : -1;
    for (int c = sc + step; c != ec; c += step)
        if (grid[sr][c] != nullptr)
            return false;
    return true;
}

bool Board::isPathClearVertical(int sr, int sc, int er, int ec) const {
    int step = (er > sr) ? 1 : -1;
    for (int r = sr + step; r != er; r += step)
        if (grid[r][sc] != nullptr)
            return false;
    return true;
}

bool Board::isPathClearDiagonal(int sr, int sc, int er, int ec) const {
    int dr = (er > sr) ? 1 : -1;
    int dc = (ec > sc) ? 1 : -1;
    int r = sr + dr;
    int c = sc + dc;
    while (r != er and c != ec) {
        if (grid[r][c] != nullptr) return false;
        r += dr;
        c += dc;
    }
    return true;
}

void Board::print() const {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (grid[r][c])
                cout << grid[r][c]->getSymbol();
            else 
                cout << "-";
            
        }
        cout << endl;
    }
}

void Board::initialize() {
    
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
            delete grid[i][j], grid[i][j] = nullptr;

 
    for (int i = 0; i < 8; ++i) {
        grid[1][i] = new Pawn(BLACK);
        grid[6][i] = new Pawn(WHITE);
    }


    grid[0][0] = new Rook(BLACK); grid[0][7] = new Rook(BLACK);
    grid[7][0] = new Rook(WHITE); grid[7][7] = new Rook(WHITE);

   
    grid[0][1] = new Knight(BLACK); grid[0][6] = new Knight(BLACK);
    grid[7][1] = new Knight(WHITE); grid[7][6] = new Knight(WHITE);

  
    grid[0][2] = new Bishop(BLACK); grid[0][5] = new Bishop(BLACK);
    grid[7][2] = new Bishop(WHITE); grid[7][5] = new Bishop(WHITE);


    grid[0][3] = new Queen(BLACK); grid[7][3] = new Queen(WHITE);


    grid[0][4] = new King(BLACK); grid[7][4] = new King(WHITE);
}

void Board::clearHighlight() {
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            highlight[i][j] = false;
}

void Board::computeHighlight(int sr, int sc) {
    clearHighlight();

    Piece* p = grid[sr][sc];
    if (!p) return;

    for (int r = 0; r < 8; ++r) {

        for (int c = 0; c < 8; ++c){
            if (p->isLegal(this, sr, sc, r, c))
                highlight[r][c] = true;
        }
    }
}

void Board::printWithHighlight() const {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (highlight[r][c]) {

                if (grid[r][c] == nullptr) {
                    color(7);
                    cout << "*";  
                }
                else {
                    color(4);
                    cout<< grid[r][c]->getSymbol();

                }
            }
            
            else if (grid[r][c]) {
                color(7);
                cout << grid[r][c]->getSymbol();
            }
            
            else {
                color(7);
                cout << "-";
            }
            
        }
        cout << endl;
    }
    cout << endl;
}

void Board::save(int turn) {
    ofstream wtr("haha.txt");
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++)
        {
            if (grid[i][j] != nullptr)
                wtr << grid[i][j]->getSymbol();
            else
                wtr << "-";
        }
        wtr << endl;
    }

    wtr << turn << endl;
}

void Board::load(int &turn) {
    ifstream rdr("haha.txt");
    
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            delete grid[i][j];
            grid[i][j] = nullptr;
        }
    }

    char ch;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {

            rdr >> ch;
            Color color;
            if (ch == '-') continue;

            color = isupper(ch) ? WHITE : BLACK;
            ch = tolower(ch);

            switch (ch) {
            case 'r': grid[row][col] = new Rook(color); break;
            case 'n': grid[row][col] = new Knight(color); break;
            case 'b': grid[row][col] = new Bishop(color); break;
            case 'q': grid[row][col] = new Queen(color); break;
            case 'k': grid[row][col] = new King(color); break;
            case 'p': grid[row][col] = new Pawn(color); break;
            default: break;
            }
        }
        rdr.ignore();
    }

    rdr >> turn;

    rdr.close();
   
}

bool Board::isInCheck(Color color)  {
    int kingRow = -1, kingCol = -1;

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            Piece* piece = grid[r][c];
            if (piece and piece->getColor() == color) {
          
                King* king = dynamic_cast<King*>(piece);
                if (king) {
                    kingRow = r;
                    kingCol = c;
                    break;
                }
            }
        }
        if (kingRow != -1) break;
    }

    if (kingRow == -1 or kingCol == -1) {
        cout << "Error: King not found for color " << (color == WHITE ? "WHITE" : "BLACK") << endl;
        return false;
    }

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece* attacker = grid[r][c];
            if (attacker and attacker->getColor() != color) {
                if (attacker->isLegal(this, r, c, kingRow, kingCol)) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool Board::isSelfCheck(int sr, int sc, int er, int ec, Color color) {
  
    Piece* moving = grid[sr][sc];
    Piece* captured = grid[er][ec];
    
    grid[er][ec] = moving;
    grid[sr][sc] = nullptr;

    bool inCheck = isInCheck(color);

    grid[sr][sc] = moving;
    grid[er][ec] = captured;

    return inCheck;
}

bool Board::hasLegalMove(Color color) {
    for (int sr = 0; sr < 8; ++sr) {
        for (int sc = 0; sc < 8; ++sc) {
            Piece* piece = grid[sr][sc];
            if (piece and piece->getColor() == color) {
                for (int er = 0; er < 8; ++er) {
                    for (int ec = 0; ec < 8; ++ec) {
                        if (piece->isLegal(this, sr, sc, er, ec)) {
                            if (!isSelfCheck(sr, sc, er, ec, color)) 
                                return true; 
                            
                        }
                    }
                }
            }
        }
    }
    return false; 
}

char Board::promotePawn() {
    char choice;
    gotoRowCol(50, 130);
    cout << "Promote your pawn to (Q)ueen, (R)ook, (B)ishop, or (K)night: ";
    cin >> choice;

    gotoRowCol(50, 130);
   cout << "                                                              ";

    choice = toupper(choice);
    while (choice != 'Q' and choice != 'R' and choice != 'B' and choice != 'K') {
        gotoRowCol(70, 130);
        cout << "Invalid choice. Please choose (Q)ueen, (R)ook, (B)ishop, or (K)night: ";
        cin >> choice;
        gotoRowCol(70, 130);
        cout << "                                                                       ";
        choice = toupper(choice);
    }

    return choice;
}

void Board::handlePawnPromotion(int row, int col) {
    Piece* oldPiece = getPiece(row, col);
    if (!oldPiece or (oldPiece->getSymbol() != 'P' and oldPiece->getSymbol() != 'p'))
        return;  

    Color color = oldPiece->getColor();
    char choice = promotePawn();
    delete oldPiece;

    Piece* promoted = nullptr;
    switch (choice) {
    case 'Q': promoted = new Queen(color); break;
    case 'R': promoted = new Rook(color); break;
    case 'B': promoted = new Bishop(color); break;
    case 'K': promoted = new Knight(color); break;
    }

    setPiece(row, col, promoted);
}

void Board::play() {
    int turn = 0;
    int choice;
    cout << "1. Start New Game" << endl;
    cout << "2. Load Game" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 2)
        load(turn);
    else 
        initialize();
    

    int sr, sc, er, ec;

    do {
        system("cls");
        print();

        Color currentPlayer = (turn % 2 == 0) ? WHITE : BLACK;
        cout << endl;
        cout << "Player " << (currentPlayer == WHITE ? "WHITE" : "BLACK") << "'s turn" << endl;

        Piece* selected = nullptr;

        do {
            cout << "Click to select your piece..." << endl;;
            getRowColbyLeftClick(sr, sc);
            selected = getPiece(sr, sc);

            if (!selected or selected->getColor() != currentPlayer) {
                cout << "Invalid piece. Choose one of your own." << endl;
                Sleep(1000);
                system("cls");
                print();
            }
        } while (!selected or selected->getColor() != currentPlayer);

        computeHighlight(sr, sc);
        system("cls");
        printWithHighlight();

        cout << "Click to select the destination..." << endl;;
        getRowColbyLeftClick(er, ec);

        if (selected->isLegal(this, sr, sc, er, ec) and
            !isSelfCheck(sr, sc, er, ec, currentPlayer)) {

            movePiece(sr, sc, er, ec);
            turn++;
            clearHighlight();

            save(turn);

            Color opponent = (currentPlayer == WHITE) ? BLACK : WHITE;

            if (isInCheck(opponent)) {
                if (!hasLegalMove(opponent)) {
                    system("cls");
                    print();
                    cout<< endl;
                    cout << "Checkmate! "
                        << (currentPlayer == WHITE ? "WHITE" : "BLACK") << " wins!" << endl;
                    break;
                }
                else {
                    cout << (opponent == WHITE ? "WHITE" : "BLACK") << " is in check!" << endl;
                    Sleep(1500);
                }
            }
            else {
                if (!hasLegalMove(opponent)) {
                    system("cls");
                    print();
                    cout << endl;
                    cout << "Stalemate! It's a draw." << endl;;
                    break;
                }
            }

        }
        else {
            cout << "Illegal move or can be a self-check!" << endl;
            Sleep(1500);
            clearHighlight();
        }

        if (turn >= 10)
            turn = 1;

    } while (true);
}