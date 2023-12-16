#ifndef RELATIONAL_H
#define RELATIONAL_H

#include <iostream>

using namespace std;

#include "operator.h"
#include "../bplustree/multimap.h"
#include "resultset.h"

class Relational : public Operator{
public:
    Relational();
    Relational(string tok);
    virtual int prec();
    TOKEN_TYPES TypeOf(){return RELATIONALOP;}
    string getOp(){return _op;}
    // virtual double evaluate(double num1, double num2);
    ResultSet* evaluate(vector<MMap<string,long>>& table,map_sl fields,string f, string k);
    void print(ostream& outs=cout) const{outs << _op;}
    friend ostream& operator<<(ostream& outs, const Relational& op){
        op.print();
        return outs;
    }
    string get_token(){return getOp();}



    private:
    int _prec;
    string _op;
};
#endif /* RELATIONAL_H */
