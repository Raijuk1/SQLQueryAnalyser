#include "leftparen.h"

LeftParen::LeftParen(){
    _lp = "(";
}
void LeftParen::print(ostream& outs) const{
    outs << _lp;
}
