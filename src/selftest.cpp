#include "engine.h"
namespace vexron {
bool runSelfTests(){Position p=startPosition();if(p.board[0]!='R'||p.board[4]!='K'||p.board[60]!='k'||p.board[63]!='r')return false;if(evaluateMaterial(p)!=0||squareName(0)!="a1"||squareName(63)!="h8")return false;if(legalMoves(p).size()!=20)return false;Move m;if(!parseUciMove(p,"e2e4",m)||!makeMove(p,m))return false;if(p.board[28]!='P'||p.enPassant!=20||p.whiteToMove)return false;Position q;if(!parseFen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",q))return false;if(legalMoves(q).size()!=20)return false;return true;}
}
