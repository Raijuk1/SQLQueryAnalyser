#include "tokenstr.h"

 TokenStr::TokenStr(){

 }
 TokenStr::TokenStr(string token){
    tok = token;
 }
 void TokenStr::print(ostream& outs) const{
    outs << tok;
 }
