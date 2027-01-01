#include "engine.h"
namespace vexron {
bool runSelfTests(){Position p=startPosition();if(p.board[0]!='R'||p.board[4]!='K'||p.board[60]!='k'||p.board[63]!='r'||p.board[8]!='P'||p.board[55]!='p')return false;if(evaluateMaterial(p)!=0||squareName(0)!="a1"||squareName(63)!="h8")return false;if(legalMoves(p).size()!=20)return false;Position q;if(!parseFen(toFen(p),q)||toFen(q)!=toFen(p))return false;Move e=parseUciMove(p,"e2e4");if(e.from<0||!makeMove(p,e)||p.board[28]!='P'||p.enPassant!=20)return false;return true;}
}
