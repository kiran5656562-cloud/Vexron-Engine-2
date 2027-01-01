#include "engine.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cmath>
namespace vexron {
namespace {
bool white(char p){return p>='A'&&p<='Z';}
bool inside(int f,int r){return f>=0&&f<8&&r>=0&&r<8;}
bool sameSide(char a,char b){return a!='.'&&b!='.'&&white(a)==white(b);}
void add(std::vector<Move>& m,int from,int to,char promo=0){m.push_back({from,to,promo});}
void pseudo(const Position& p,std::vector<Move>& out){
 const int dfN[]={1,2,2,1,-1,-2,-2,-1},drN[]={2,1,-1,-2,-2,-1,1,2};
 const int dfK[]={1,1,0,-1,-1,-1,0,1},drK[]={0,1,1,1,0,-1,-1,-1};
 for(int s=0;s<64;++s){char pc=p.board[s];if(pc=='.'||white(pc)!=p.whiteToMove)continue;
  int f=s%8,r=s/8;char t=static_cast<char>(std::tolower(static_cast<unsigned char>(pc)));
  if(t=='p'){
   int d=white(pc)?1:-1, home=white(pc)?1:6, last=white(pc)?7:0;
   int nr=r+d;
   if(inside(f,nr)&&p.board[nr*8+f]=='.'){
    if(nr==last){for(char q:std::string("qrbn"))add(out,s,nr*8+f,white(pc)?q:static_cast<char>(std::toupper(q)));}
    else {add(out,s,nr*8+f);if(r==home&&p.board[(r+2*d)*8+f]=='.')add(out,s,(r+2*d)*8+f);}
   }
   for(int x:{-1,1}){int nf=f+x;if(!inside(nf,nr))continue;int to=nr*8+nf;
    if((p.board[to]!='.'&&!sameSide(pc,p.board[to]))||to==p.enPassant){
     if(nr==last){for(char q:std::string("qrbn"))add(out,s,to,white(pc)?q:static_cast<char>(std::toupper(q)));}
     else add(out,s,to);
    }
   }
  } else if(t=='n'||t=='k'){
   for(int i=0;i<8;++i){int nf=f+(t=='n'?dfN[i]:dfK[i]),nr=r+(t=='n'?drN[i]:drK[i]);if(inside(nf,nr)){int to=nr*8+nf;if(!sameSide(pc,p.board[to]))add(out,s,to);}}
   if(t=='k'&&r==(white(pc)?0:7)&&f==4){
    std::string rights=white(pc)?"KQ":"kq";int base=white(pc)?0:56;
    if(p.castling.find(rights[0])!=std::string::npos&&p.board[base+5]=='.'&&p.board[base+6]=='.'&&p.board[base+7]==(white(pc)?'R':'r'))add(out,s,base+6);
    if(p.castling.find(rights[1])!=std::string::npos&&p.board[base+1]=='.'&&p.board[base+2]=='.'&&p.board[base+3]=='.'&&p.board[base]==(white(pc)?'R':'r'))add(out,s,base+2);
   }
  } else {
   int dirs[8][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};
   for(int i=0;i<8;++i){bool diagonal=i>=4;if(t=='b'&&!diagonal)continue;if(t=='r'&&diagonal)continue;
    for(int step=1;step<8;++step){int nf=f+dirs[i][0]*step,nr=r+dirs[i][1]*step;if(!inside(nf,nr))break;int to=nr*8+nf;if(sameSide(pc,p.board[to]))break;add(out,s,to);if(p.board[to]!='.')break;}
   }
  }
 }
}
}
bool isSquareAttacked(const Position& p,int sq,bool byWhite){
 int f=sq%8,r=sq/8;
 int pawnR=r+(byWhite?-1:1);
 for(int x:{-1,1}){int nf=f+x;if(inside(nf,pawnR)){char c=p.board[pawnR*8+nf];if(c==(byWhite?'P':'p'))return true;}}
 const int nfN[]={1,2,2,1,-1,-2,-2,-1},nrN[]={2,1,-1,-2,-2,-1,1,2};
 for(int i=0;i<8;++i){int x=f+nfN[i],y=r+nrN[i];if(inside(x,y)&&p.board[y*8+x]==(byWhite?'N':'n'))return true;}
 for(int y=-1;y<=1;++y)for(int x=-1;x<=1;++x)if(x||y){int a=f+x,b=r+y;if(inside(a,b)&&p.board[b*8+a]==(byWhite?'K':'k'))return true;}
 int dirs[8][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};
 for(int i=0;i<8;++i)for(int k=1;k<8;++k){int x=f+dirs[i][0]*k,y=r+dirs[i][1]*k;if(!inside(x,y))break;char c=p.board[y*8+x];if(c=='.')continue;if(white(c)==byWhite){char t=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));if(t=='q'||(i<4&&t=='r')||(i>=4&&t=='b'))return true;}break;}
 return false;
}
bool inCheck(const Position& p,bool w){char king=w?'K':'k';for(int i=0;i<64;++i)if(p.board[i]==king)return isSquareAttacked(p,i,!w);return true;}
bool makeMove(Position& p,const Move& m){
 if(m.from<0||m.from>=64||m.to<0||m.to>=64)return false;
 char pc=p.board[m.from];if(pc=='.'||white(pc)!=p.whiteToMove)return false;
 char target=p.board[m.to];bool w=p.whiteToMove;int ff=m.from%8,tf=m.to%8;
 if(std::tolower(static_cast<unsigned char>(pc))=='k'&&std::abs(tf-ff)==2){
  int row=m.from/8;if(isSquareAttacked(p,m.from,!w)||isSquareAttacked(p,row*8+(ff+tf)/2,!w)||isSquareAttacked(p,m.to,!w))return false;
 }
 if(std::tolower(static_cast<unsigned char>(pc))=='p'&&m.to==p.enPassant&&target=='.'&&ff!=tf)p.board[m.to+(w?-8:8)]='.';
 p.board[m.to]=m.promotion?m.promotion:pc;p.board[m.from]='.';
 if(std::tolower(static_cast<unsigned char>(pc))=='k'&&std::abs(tf-ff)==2){int row=m.from/8;if(tf>ff){p.board[row*8+5]=p.board[row*8+7];p.board[row*8+7]='.';}else{p.board[row*8+3]=p.board[row*8]=p.board[row*8];p.board[row*8+3]=p.board[row*8];p.board[row*8]='.';}}
 if(pc=='K'){p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'K'),p.castling.end());p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'Q'),p.castling.end());}
 if(pc=='k'){p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'k'),p.castling.end());p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'q'),p.castling.end());}
 if(m.from==0||m.to==0)p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'Q'),p.castling.end());
 if(m.from==7||m.to==7)p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'K'),p.castling.end());
 if(m.from==56||m.to==56)p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'q'),p.castling.end());
 if(m.from==63||m.to==63)p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'k'),p.castling.end());
 p.enPassant=-1;if(std::tolower(static_cast<unsigned char>(pc))=='p'&&std::abs(m.to-m.from)==16)p.enPassant=(m.to+m.from)/2;
 p.halfmoveClock=(std::tolower(static_cast<unsigned char>(pc))=='p'||target!='.')?0:p.halfmoveClock+1;if(!w)++p.fullmoveNumber;p.whiteToMove=!w;if(p.castling.empty())p.castling="-";
 return true;
}
std::vector<Move> legalMoves(const Position& p){std::vector<Move> a,b;pseudo(p,a);for(const auto&m:a){Position q=p;if(makeMove(q,m)&&!inCheck(q,p.whiteToMove))b.push_back(m);}return b;}
std::string moveToUci(const Move&m){std::string s=squareName(m.from)+squareName(m.to);if(m.promotion)s+=static_cast<char>(std::tolower(static_cast<unsigned char>(m.promotion)));return s;}
bool parseUciMove(const Position&p,const std::string&s,Move&out){for(const auto&m:legalMoves(p))if(moveToUci(m)==s){out=m;return true;}return false;}
}
