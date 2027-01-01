#include "engine.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
namespace {
void identity(){std::cout<<"id name Vexron Engine 0.2\nid author Vexron Chess\nuciok"<<std::endl;}
}
int main(int argc,char**){
 if(argc>1)return vexron::runSelfTests()?0:1;
 vexron::Position pos=vexron::startPosition();std::string line;
 while(std::getline(std::cin,line)){std::istringstream in(line);std::string cmd;in>>cmd;
  if(cmd=="uci")identity();
  else if(cmd=="isready")std::cout<<"readyok"<<std::endl;
  else if(cmd=="ucinewgame")pos=vexron::startPosition();
  else if(cmd=="position"){std::string kind;in>>kind;vexron::Position next;bool ok=false;
   if(kind=="startpos"){next=vexron::startPosition();ok=true;}
   else if(kind=="fen"){std::string fen,part;for(int i=0;i<6&&in>>part;++i){if(i)fen+=' ';fen+=part;}ok=vexron::parseFen(fen,next);}
   if(ok){pos=next;std::string token;if(in>>token&&token=="moves")while(in>>token){vexron::Move m;if(!vexron::parseUciMove(pos,token,m)||!vexron::makeMove(pos,m))break;}}
   else std::cout<<"info string invalid position"<<std::endl;
  }else if(cmd=="go"){int depth=4;std::string token;while(in>>token)if(token=="depth")in>>depth;depth=std::max(1,std::min(depth,8));int nodes=0;auto best=vexron::searchBestMove(pos,depth,nodes);std::cout<<"info depth "<<depth<<" nodes "<<nodes<<std::endl;std::cout<<"bestmove "<<(best.from<0?"0000":vexron::moveToUci(best))<<std::endl;
  }else if(cmd=="quit")break;
 }
 return 0;
}
