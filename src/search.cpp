#include "engine.h"
#include <algorithm>
#include <limits>
namespace vexron {
namespace {
constexpr int INF=1000000,MATE=900000;
int negamax(const Position&p,int depth,int alpha,int beta,int ply){if(depth<=0)return evaluateMaterial(p);auto moves=legalMoves(p);if(moves.empty())return inCheck(p,p.whiteToMove)?-MATE+ply:0;int best=-INF;for(const auto&m:moves){Position q=p;makeMove(q,m);int score=-negamax(q,depth-1,-beta,-alpha,ply+1);best=std::max(best,score);alpha=std::max(alpha,score);if(alpha>=beta)break;}return best;}
}
Move findBestMove(const Position&p,int depth){auto moves=legalMoves(p);if(moves.empty())return {};Move best=moves.front();int alpha=-INF;for(const auto&m:moves){Position q=p;makeMove(q,m);int score=-negamax(q,depth-1,-INF,-alpha,1);if(score>alpha){alpha=score;best=m;}}return best;}
}
