#include "engine.h"
#include <algorithm>
#include <limits>
namespace vexron {
namespace {
int score(const Position&p){int v=evaluateMaterial(p);return p.whiteToMove?v:-v;}
int negamax(const Position&p,int depth,int alpha,int beta,int ply){
 auto moves=legalMoves(p);if(moves.empty())return inCheck(p,p.whiteToMove)?-30000+ply:0;
 if(depth<=0)return score(p);
 int best=-31000;
 for(const auto&m:moves){Position q=p;makeMove(q,m);int v=-negamax(q,depth-1,-beta,-alpha,ply+1);best=std::max(best,v);alpha=std::max(alpha,v);if(alpha>=beta)break;}
 return best;
}
}
Move searchBestMove(const Position&p,int depth,int&nodes){nodes=0;auto moves=legalMoves(p);if(moves.empty())return {};Move best=moves.front();int bestScore=-31000,alpha=-31000;for(const auto&m:moves){Position q=p;makeMove(q,m);++nodes;int v=-negamax(q,std::max(0,depth-1),-31000,-alpha,1);if(v>bestScore){bestScore=v;best=m;}alpha=std::max(alpha,v);}return best;}
}
