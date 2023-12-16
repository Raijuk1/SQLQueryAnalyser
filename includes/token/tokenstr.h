#ifndef TOKENSTR_H
#define TOKENSTR_H
#include <iostream>
#include <iomanip>

using namespace std;

#include "universal.h"
#include "constants.h"

class TokenStr : public Token{
public:
    TokenStr();
    TokenStr(string token);
    TOKEN_TYPES type_of(){return TOKENSTR;}
    void print(ostream& outs=cout) const;
    string get_token(){return tok;}
    friend ostream& operator<<(ostream& outs, const TokenStr& tk_string){
        tk_string.print();
        return outs;
    }
    string getTokenStr(){
        return tok;
    }

private:
    string tok;
    TOKEN_TYPES _types = TOKENSTR;
};

#endif /* TOKENSTR_H */
