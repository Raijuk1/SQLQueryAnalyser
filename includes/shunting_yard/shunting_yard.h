#ifndef SHUNTING_YARD
#define SHUNTING_YARD
#include "../queue/MyQueue.h"
#include "../stack/MyStack.h"
#include "../token/universal.h"
#include "../token/constantsT.h"
#include "../token/operator.h"
#include "../token/tokenstr.h"
#include "../token/relational.h"
#include "../token/logical.h"
#include "../token/leftparen.h"
#include "../token/rightparen.h"
#include <iostream>
#include <cassert>
using namespace std;

class ShuntingYard{
    public:
        ShuntingYard();
        ShuntingYard(Queue<Token*> infix);
        Queue<Token*> postfix();
        void infix(Queue<Token*> infix);
        Queue<Token*> postfix(Queue<Token*> infix);
        void print(ostream& outs=cout)const;

    private:
        Queue<Token*> _in;
};

#endif /* SHUNTING_YARD */
