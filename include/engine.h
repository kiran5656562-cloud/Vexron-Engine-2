#pragma once
#include <array>
#include <string>
#include <vector>
namespace vexron {
struct Position {
    // a1 = 0, h8 = 63; uppercase is White.
    std::array<char,64> board{};
    bool whiteToMove=true;
    int halfmoveClock=0, fullmoveNumber=1;
    std::string castling="KQkq";
    int enPassant=-1;
};
struct Move { int from=-1, to=-1; char promotion=0; };
Position startPosition();
bool parseFen(const std::string&, Position&);
std::string toFen(const Position&);
int evaluateMaterial(const Position&);
std::string squareName(int);
bool isSquareAttacked(const Position&,int,bool);
bool inCheck(const Position&,bool);
std::vector<Move> legalMoves(const Position&);
bool makeMove(Position&,const Move&);
std::string moveToUci(const Move&);
bool parseUciMove(const Position&,const std::string&,Move&);
Move searchBestMove(const Position&,int,int&);
bool runSelfTests();
}
