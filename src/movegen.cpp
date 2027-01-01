#include "engine.h"
#include <algorithm>
#include <cctype>
#include <sstream>
namespace vexron {
namespace {
bool white(char p){return p>='A'&&p<='Z';}
bool own(char p,bool w){return p!='.'&&white(p)==w;}
bool inside(int f,int r){return f>=0&&f<8&&r>=0&&r<8;}
}
bool isSquareAttacked(const Position& p,int sq,bool byWhite){
 int f=sq%8,r=sq/8, pawnR=r+(byWhite?-1:1);
 for(int df:{-1,1}) if(inside(f+df,pawnR)&&p.board[(pawnR)*8+f+df]==(byWhite?'P':'p')) return true;
 const int kf[8]={1,2,2,1,-1,-2,-2,-1},kr[8]={2,1,-1,-2,-2,-1,1,2};
 for(int i=0;i<8;i++) if(inside(f+kf[i],r+kr[i])&&p.board[(r+kr[i])*8+f+kf[i]]==(byWhite?'N':'n')) return true;
 for(int df=-1;df<=1;df++)for(int dr=-1;dr<=1;dr++)if(df||dr)if(inside(f+df,r+dr)&&p.board[(r+dr)*8+f+df]==(byWhite?'K':'k'))return true;
 const int dirs[8][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};
 for(int d=0;d<8;d++){int x=f+dirs[d][0],y=r+dirs[d][1];while(inside(x,y)){char q=p.board[y*8+x];if(q!='.'){if(white(q)==byWhite){char t=static_cast<char>(std::tolower(static_cast<unsigned char>(q)));if(t=='q'||(d<4&&t=='r')||(d>=4&&t=='b'))return true;}break;}x+=dirs[d][0];y+=dirs[d][1];}}
 return false;
}
bool inCheck(const Position&p,bool w){char king=w?'K':'k';for(int i=0;i<64;i++)if(p.board[i]==king)return isSquareAttacked(p,i,!w);return true;}
bool makeMove(Position& p,const Move&m){
 if(m.from<0||m.from>=64||m.to<0||m.to>=64||p.board[m.from]=='.'||!own(p.board[m.from],p.whiteToMove))return false;
 char piece=p.board[m.from], target=p.board[m.to];bool w=p.whiteToMove;int ff=m.from%8,fr=m.from/8,tf=m.to%8,tr=m.to/8;
 if(target!='.'&&own(target,w))return false;
 if(m.enPassant){if(std::tolower(static_cast<unsigned char>(piece))!='p'||m.to!=p.enPassant)return false;p.board[m.to+(w?-8:8)]='.';}
 if(m.castle){if(std::tolower(static_cast<unsigned char>(piece))!='k'||std::abs(tf-ff)!=2)return false;int rookFrom=tf>ff?m.from+3:m.from-4,rookTo=tf>ff?m.from+1:m.from-1;p.board[rookTo]=p.board[rookFrom];p.board[rookFrom]='.';}
 p.board[m.to]=piece;p.board[m.from]='.';
 if(m.promotion)p.board[m.to]=w?static_cast<char>(std::toupper(static_cast<unsigned char>(m.promotion))):static_cast<char>(std::tolower(static_cast<unsigned char>(m.promotion)));
 if(piece=='K') {p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'K'),p.castling.end());p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'Q'),p.castling.end());}
 if(piece=='k'){p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'k'),p.castling.end());p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'q'),p.castling.end());}
 if(m.from==0||m.to==0)p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'Q'),p.castling.end());
 if(m.from==7||m.to==7)p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'K'),p.castling.end());
 if(m.from==56||m.to==56)p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'q'),p.castling.end());
 if(m.from==63||m.to==63)p.castling.erase(std::remove(p.castling.begin(),p.castling.end(),'k'),p.castling.end());
 p.enPassant=-1;if(std::tolower(static_cast<unsigned char>(piece))=='p'&&std::abs(tr-fr)==2)p.enPassant=(m.from+m.to)/2;
 p.halfmoveClock=(std::tolower(static_cast<unsigned char>(piece))=='p'||target!='.'||m.enPassant)?0:p.halfmoveClock+1;
 if(!w)p.fullmoveNumber++;p.whiteToMove=!w;return true;
}
std::vector<Move> legalMoves(const Position&p){
 std::vector<Move> out;bool w=p.whiteToMove;
 auto add=[&](int a,int b,char promo=0,bool ep=false,bool castle=false){Position q=p;Move m{a,b,promo,ep,castle};if(makeMove(q,m)&&!inCheck(q,w))out.push_back(m);};
 for(int a=0;a<64;a++){char pc=p.board[a];if(!own(pc,w))continue;int f=a%8,r=a/8;char t=static_cast<char>(std::tolower(static_cast<unsigned char>(pc)));
 if(t=='p'){int dir=w?1:-1,nr=r+dir;if(inside(f,nr)&&p.board[nr*8+f]=='.'){if(nr==0||nr==7)for(char pr:std::string("qrbn"))add(a,nr*8+f,pr);else add(a,nr*8+f);if(r==(w?1:6)&&p.board[(r+2*dir)*8+f]=='.')add(a,(r+2*dir)*8+f);}for(int df:{-1,1})if(inside(f+df,nr)){int b=nr*8+f+df;if((p.board[b]!='.'&&!own(p.board[b],w))||b==p.enPassant){if(nr==0||nr==7)for(char pr:std::string("qrbn"))add(a,b,pr,b==p.enPassant);else add(a,b,0,b==p.enPassant);}}}
 else if(t=='n'){int ds[8][2]={{1,2},{2,1},{2,-1},{1,-2},{-1,-2},{-2,-1},{-2,1},{-1,2}};for(auto&d:ds){int x=f+d[0],y=r+d[1];if(inside(x,y)&&!own(p.board[y*8+x],w))add(a,y*8+x);}}
 else {int ds[8][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};for(int d=0;d<8;d++){if(t=='b'&&d<4)continue;if(t=='r'&&d>=4)continue;for(int x=f+ds[d][0],y=r+ds[d][1];inside(x,y);x+=ds[d][0],y+=ds[d][1]){int b=y*8+x;if(own(p.board[b],w))break;add(a,b);if(p.board[b]!='.'||t=='k')break;}}}
 }
 // Castling: king and rook must be present, intervening squares empty and unattacked.
 int home=w?4:60;char king=w?'K':'k',rook=w?'R':'r';if(p.board[home]==king&&!inCheck(p,w)){
 auto castle=[&](bool ks){std::string right=w?(ks?"K":"Q"):(ks?"k":"q");int rookSq=home+(ks?3:-4);int step=ks?1:-1;int transit=home+step,dest=home+2*step;bool ok=p.castling.find(right)!=std::string::npos&&p.board[rookSq]==rook&&p.board[transit]=='.'&&p.board[dest]=='.'&&!isSquareAttacked(p,transit,!w)&&!isSquareAttacked(p,dest,!w);if(!ks&&p.board[home-3]!='.')ok=false;if(ok)add(home,dest,0,false,true);};
 castle(true);castle(false);
 }
 return out;
}
std::string moveToUci(const Move&m){if(m.from<0)return "0000";std::string s=squareName(m.from)+squareName(m.to);if(m.promotion)s+=static_cast<char>(std::tolower(static_cast<unsigned char>(m.promotion)));return s;}
Move parseUciMove(const Position&p,const std::string&s){for(const Move&m:legalMoves(p))if(moveToUci(m)==s)return m;return {};}
}
