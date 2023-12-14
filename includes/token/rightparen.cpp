#include "rightparen.h"

RightParen::RightParen(){
    _rp = ")";
}
void RightParen::print(ostream& outs) const{
    outs << _rp;
}
