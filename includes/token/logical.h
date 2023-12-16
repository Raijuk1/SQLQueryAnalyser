#ifndef LOGICAL_H
#define LOGICAL_H
#include <iostream>
using namespace std;
#include "../bplustree/multimap.h"
#include "resultset.h"
#include "operator.h"
#include "universal.h"
#include <algorithm>
class Logical: public Operator{
public:
    Logical();
    Logical(string tok);
    virtual int prec();
    TOKEN_TYPES TypeOf(){return LOGICALOP;}
    string getOp(){return _op;}
    // virtual double evaluate(double num1, double num2);
    ResultSet* evaluate(vector<MMap<string,long>>& table,map_sl fields,vectorlong f, vectorlong k);
    void print(ostream& outs=cout) const{
        outs << _op;
    }
    friend ostream& operator<<(ostream& outs, const Logical& op){
        op.print();
        return outs;
    }
    string get_token(){return getOp();}


    private:
    int _prec;
    string _op;
};

#endif /* LOGICAL_H */
