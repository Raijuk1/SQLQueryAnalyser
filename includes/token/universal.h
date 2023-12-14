#ifndef UNIVERSAL_H
#define UNIVERSAL_H

#include <iostream>
using namespace std;
#include "../tokenizer/constants.h"
#include "../table/typedefs.h"

class Token
{
public:
    Token();
    Token(string token):_tok_str(token){}
    friend ostream& operator<<(ostream& outs, const Token& token){return outs;}
    virtual void print(ostream& outs=cout) const{}
    virtual TOKEN_TYPES TypeOf();
    string get_token(){return _tok_str;}
    //virtual void info();//no clue if this is even needed or what this does


    private:
    string _tok_str;
    TOKEN_TYPES _type;
};


#endif /* UNIVERSAL_H */
