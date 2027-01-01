#include "engine.h"
#include <sstream>
#include <cctype>
namespace vexron {
Position startPosition(){Position p;p.board.fill('.');constexpr char back[8]={'R','N','B','Q','K','B','N','R'};for(int f=0;f<8;f++){p.board[f]=back[f];p.board[8+f]='P';p.board[48+f]='p';p.board[56+f]=static_cast<char>(back[f]-'A'+'a');}return p;}
std::string squareName(int s){if(s<0||s>=64)return "??";std::string n="a1";n[0]=char('a'+s%8);n[1]=char('1'+s/8);return n;}
bool parseFen(const std::string&fen,Position&out){std::istringstream in(fen);std::string board,side,castle,ep;int half=0,full=1;if(!(in>>board>>side>>castle>>ep>>half>>full))return false;Position p;p.board.fill('.');int rank=7,file=0;for(char c:board){if(c=='/'){if(file!=8||rank==0)return false;rank--;file=0;}else if(c>='1'&&c<='8')file+=c-'0';else if(std::string("pnbrqkPNBRQK").find(c)!=std::string::npos){if(file>=8)return false;p.board[rank*8+file++]=c;}else return false;}if(rank!=0||file!=8||(side!="w"&&side!="b"))return false;p.whiteToMove=side=="w";p.castling=castle=="-"?"":castle;p.enPassant=-1;if(ep!="-"){if(ep.size()!=2||ep[0]<'a'||ep[0]>'h'||ep[1]<'1'||ep[1]>'8')return false;p.enPassant=(ep[1]-'1')*8+ep[0]-'a';}p.halfmoveClock=half;p.fullmoveNumber=full;out=p;return true;}
std::string toFen(const Position&p){std::string s;for(int r=7;r>=0;r--){int empty=0;for(int f=0;f<8;f++){char c=p.board[r*8+f];if(c=='.')empty++;else{if(empty){s+=char('0'+empty);empty=0;}s+=c;}}if(empty)s+=char('0'+empty);if(r)s+='/';}s+=p.whiteToMove?" w ":" b ";s+=p.castling.empty()?"-":p.castling;s+=' ';s+=p.enPassant<0?"-":squareName(p.enPassant);s+=' ';s+=std::to_string(p.halfmoveClock)+" "+std::to_string(p.fullmoveNumber);return s;}
}
