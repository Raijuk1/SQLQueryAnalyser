#ifndef OPERATOR_H
#define OPERATOR_H

#include <iostream>
#include "universal.h"
using namespace std;

class Operator:public Token
{
public:
    Operator();
    Operator(string tok);
    virtual int prec();
    TOKEN_TYPES TypeOf(){return OPERATOR;}
    string getOp();
    string get_token(){return _op;}
    // virtual double evaluate(double num1, double num2);
    // virtual vectorstr evaluate(string tok1, string tok2);
    void print(ostream& outs=cout) const;
    friend ostream& operator<<(ostream& outs, const Operator& op);


    private:
    int _prec;
    string _op;
};
#endif /* OPERATOR_H */
