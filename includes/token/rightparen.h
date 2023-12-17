#ifndef RIGHTPAREN_H
#define RIGHTPAREN_H
#include "universal.h"
#include "constantsT.h"
class RightParen: public Token{
public:
    RightParen();
    friend ostream& operator<<(ostream& outs, const RightParen& rp){
        rp.print(outs);
        return outs;
    }
    void print(ostream& outs=cout) const;
    string getRP(){return _rp;}
    TOKEN_TYPES TypeOf(){return RPAREN;}

private:
    string _rp;
};
#endif /* RIGHTPAREN_H */
