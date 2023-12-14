#include "rpn.h"

RPN::RPN(){}

RPN::RPN(Queue<Token*> post){
   _q = post;
}

void RPN::print(ostream& outs, RPN printthis) const{
    outs << printthis();
}

// double RPN::rpn(){
//     Stack<Token*> sorters;
//     double final = 0;
//     while(!_q.empty()){
//         Token* popped = _q.pop();
//         switch(popped->TypeOf())//check front of q for tokentype 
//         {
//         case INTEGER:
//             //push into stack
//             sorters.push(popped);
//             break;
//         case OPERATOR:
//             //pop 2 and evaluate
//             Integer* num2 = static_cast<Integer*>(sorters.pop());
//             Integer* num1 = static_cast<Integer*>(sorters.pop());
//             Operator* op = static_cast<Operator*>(popped);
//             Integer* numC = new Integer(op->evaluate(num1->getInt(),num2->getInt()));
//             sorters.push(numC);
//             break;
//         /*case ALPHA:
//             //variables
// \            break;

//         case FUNCTION:
//         //functions like sin and cos
//             break;
//         */
//         }
        
//     }
//     Integer* _value = static_cast<Integer*>(sorters.pop());
//     final = (_value)->getInt();
//     return final;
// }

void RPN::set_input(Queue<Token*> post)
{
    _q = post;
}

const ResultSet RPN::operator()(){
    Stack<Token*> sorters;
    double final = 0;
    while(!_q.empty()){
        Token* popped = _q.pop();
        switch(popped->TypeOf())//check front of q for tokentype 
        {
        case OPERATOR:
            //pop 2 and evaluate
            // Integer* num2 = static_cast<Integer*>(sorters.pop());
            // Integer* num1 = static_cast<Integer*>(sorters.pop());
            // Operator* op = static_cast<Operator*>(popped);
            // Integer* numC = new Integer(op->evaluate(num1->getInt(),num2->getInt()));
            // sorters.push(numC);
            break;

        }
        
    }
    // Integer* _value = static_cast<Integer*>(sorters.pop());
    return ResultSet();
}
const ResultSet RPN::operator()(double variable){
    //with alphas
    Stack<Token*> sorters;
    double final = 0;
    while(!_q.empty()){
        Token* popped = _q.pop();
        switch(popped->TypeOf())//check front of q for tokentype 
        {
            // case RELATIONALOP:{
            //     TokenStr* value = static_cast<TokenStr*>(sorters.pop());
            //     TokenStr* field = static_cast<TokenStr*>(sorters.pop());
            //     Relational* op = static_cast<Relational*>(popped);
                
            // }break;
            // case LOGICALOP:{
            //     ResultSet* values = static_cast<ResultSet*>(sorters.pop());
            //     ResultSet* values1 = static_cast<ResultSet*>(sorters.pop());
            //     Logical* op = static_cast<Logical*>(popped);
            //     ResultSet* r = new ResultSet(op->evaluate())
            // }break;
            // case OPERATOR:{
            //     //pop 2 and evaluate
            //     TokenStr* num2 = static_cast<TokenStr*>(sorters.pop());
            //     TokenStr* num1 = static_cast<TokenStr*>(sorters.pop());
            //     Operator* op = static_cast<Operator*>(popped);
            //     // TokenStr* numC = new TokenStr(op->evaluate(num1->getInt(),num2->getInt()));
            //     // sorters.push(numC);
            // }break;
            // case RPAREN:{
            //     cout << "THIS SHOULDN'T BE HAPPENING" << endl;
            // }break;
            // case LPAREN:{
            //     cout << "THIS SHOUDN'T BE HAPPENING" << endl;
            // }break;
            // case TOKENSTR:{
            //     sorters.push(popped);
            // }
            
        }
        
    }
    // Integer* _value = static_cast<Integer*>(sorters.pop());
    // final = (_value)->getInt();
    // return final;
    return ResultSet();
}