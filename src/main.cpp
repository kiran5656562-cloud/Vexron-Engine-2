#include "engine.h"
#include <iostream>
#include <sstream>
#include <string>
namespace {
void uci(){std::cout<<"id name Vexron Engine\nid author Vexron Chess\nuciok"<<std::endl;}
}
int main(int argc,char**argv){using namespace vexron;if(argc>1)return runSelfTests()?0:1;Position pos=startPosition();std::string line;while(std::getline(std::cin,line)){std::istringstream in(line);std::string cmd;in>>cmd;if(cmd=="uci")uci();else if(cmd=="isready")std::cout<<"readyok"<<std::endl;else if(cmd=="ucinewgame")pos=startPosition();else if(cmd=="position"){std::string kind;in>>kind;if(kind=="startpos")pos=startPosition();else if(kind=="fen"){std::string fen,part;for(int i=0;i<6&&in>>part;i++){if(!fen.empty())fen+=' ';fen+=part;}Position parsed;if(parseFen(fen,parsed))pos=parsed;}std::string moves;if(in>>moves&&moves=="moves"){std::string u;while(in>>u){Move m=parseUciMove(pos,u);if(m.from<0)break;makeMove(pos,m);}}}else if(cmd=="go"){int depth=4;std::string word;while(in>>word)if(word=="depth")in>>depth;depth=depth<1?1:(depth>8?8:depth);Move best=findBestMove(pos,depth);std::cout<<"bestmove "<<moveToUci(best)<<std::endl;}else if(cmd=="quit")break;}return 0;}
