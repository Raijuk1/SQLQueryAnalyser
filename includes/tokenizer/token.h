#ifndef TOKEN_H
#define TOKEN_H
#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

class TokenT
{
public:
    TokenT();
    TokenT(string str, int type);
    friend ostream& operator <<(ostream& outs, const TokenT& t);
    int type() const;
    string type_string() const;
    string token_str() const;
private:
    string _token;
    int _type;
};
#endif /* TOKEN_H */
