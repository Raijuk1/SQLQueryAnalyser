#ifndef LEFT_PARANTHESIS_H
#define LEFT_PARANTHESIS_H
#include <iostream>
#include "universal.h"
using namespace std;

class LeftParen : public Token{
public:
    LeftParen();
    friend ostream& operator<<(ostream& outs, const LeftParen& lp){
        lp.print(outs);
        return outs;
    }
    void print(ostream& outs=cout) const;
    string getLP(){return _lp;}
    TOKEN_TYPES TypeOf(){return LPAREN;}

private:
    string _lp;
};
#endif /* LEFT_PARANTHESIS_H */
