#ifndef RPN_H
#define RPN_H
#include "../token/universal.h"
#include "../token/constantsT.h"
#include "../token/logical.h"
#include "../token/relational.h"
#include "../token/tokenstr.h"
#include "../token/resultset.h"
#include "../token/operator.h"
#include "../queue/MyQueue.h"
#include "../stack/MyStack.h"

class RPN
{
public:
    RPN();
    RPN(Queue<Token*> post);
    const ResultSet operator()();
    const ResultSet operator()(double variable);
    const ResultSet operator()(vector<mmap_sl>& v,map_sl& fields);
    void print(ostream& outs,RPN printthis) const ;
    //double rpn();
    void set_input(Queue<Token*> post);
    Queue<Token*> getRpn(){return _q;}
private:
    Queue<Token*> _q;
};

#endif /* RPN_H */
