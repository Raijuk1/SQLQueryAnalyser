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

const ResultSet RPN::operator()(vector<mmap_sl>& v, map_sl& fields)
{
    bool debug = true;
    Stack<Token*> result_stack;
    vector<Token*> deletethis;
    if(debug){
    if(_q.empty())
        cout << "EMPTY Q!?!?!? " << endl;
    else
        cout << "TOP OF QUEUE = " << _q.front()->get_token() << endl;
    }
    while (!_q.empty()) {
        /*
            so theres going to be at least three things 
            its always going to be in this format
            [field] [value] [op]
            last vo =
        */

        //we want to check if it's not a logical operator
        cout << "front of queue type " << _q.front()->TypeOf() << endl; 
        cout << "size of q " << _q.size() << endl;
        if (_q.front()->TypeOf() != LOGICALOP) {
            //then we KNOW we're at the situation where it's [field] [value] [op]
            Token* field;
            Token* value; 
            Relational* op;
            if(_q.size() >= 3){
                field = _q.pop();
                value = _q.pop();
                op = static_cast<Relational*>(_q.pop());
            }
            if(debug){
            cout << "field = " << field->get_token() << endl;
            cout << "value = " << value->get_token() << endl;
            cout << "op = " << op->get_token() << endl;
            cout << "q new size " << _q.size() << endl;
            }
            // if (op->get_token() == "<") {
                //this will push in a vector of long of all the recno's that are less than the value
                //first < james
            ResultSet* eval = op->evaluate(v,fields,field->get_token(),value->get_token());
            deletethis.push_back(eval);
            // cout << eval->get_result() << endl;
            result_stack.push(eval);
            // } else if (op->get_token() == "<=") {
            //     //this will push in a vector of long of all the recno's that are less than/equal to the value
            //     //last <= vo
            //     results.push();
            // } else if (op->get_token() == ">") {
            //     //this will push in a vector of long of all the recno's that are greater than the value
            //     //salary > 1000000
            // } else if (op->get_token() == ">=") {
            //     //this will push in a vector of long of all the recno's that are greater than/equal to the value
            //     //salary >= 1000000
            // } else if (op->get_token() == "=") {
            //     //this will push in values that had the specific value 
            //     //last = vo
            // }
        } else { //this will mean that this is logical operators like and/or
            cout << "we are in logical eval " << endl;
            cout << "q new size " << _q.size() << endl;
            Logical* logic_op = static_cast<Logical*>(_q.pop());
            // cout << "TOP OF STACK" << (results.top())->get_token();
            if(debug){
            if(result_stack.empty())
                cout << "RESULTS STACK IS EMPTY" << endl;
            else
                cout << "RESULTS HAS ITEMS" << endl;
            }

            ResultSet* first = static_cast<ResultSet*>(result_stack.pop());
            // cout << "TOP OF STACK" << (results.top())->get_token();
            if(debug){
                if(result_stack.empty())
                    cout << "RESULTS STACK IS EMPTY" << endl;
                else
                    cout << "RESULTS HAS ITEMS" << endl;
            }
            ResultSet* second = static_cast<ResultSet*>(result_stack.pop());
            cout << "SIZE AFTER LOGICAL POP " << _q.size() << endl;
            ResultSet* eval = static_cast<ResultSet*>(logic_op->evaluate(v,fields,first->get_result(),second->get_result()));
            deletethis.push_back(eval);
            result_stack.push(eval);
        //     if (uppercase(logic_op) == "AND") {
        //         vector<long> first = results.pop();
        //         vector<long> second = results.pop();
        //         results.push(vector_instersection(first, second));
        //     } else if (uppercase(logic_op) == "OR") {
        //         vector<long> first = results.pop();
        //         vector<long> second = results.pop();
        //         results.push(vector_union(first, second));
        //     }
        }
    }
    //     Token* popped;
    // while(!_q.empty()){// where rpn should be 
    //     cout << "======POP======" << endl;
    //     popped = _q.pop();
    //     // cout << "this is what we popped " << *popped << endl;
    //     // cout << "popped type" << popped->TypeOf() << endl;
    //     switch (popped->TypeOf())
    //     {
    //     case TOKENSTR:{
    //         cout << "pushing into result stack" << endl;
    //         result_stack.push(popped);
    //     }break;
    //     case RELATIONALOP:{
    //         TokenStr* key;
    //         TokenStr* field;
    //         // while(!result_stack.empty()){
    //             cout << "~~~~~~~~~~RESULT POP RELA x2~~~~~~~~~" << endl;
    //             // cout << "we are using an relation op " << endl;
    //             key = static_cast<TokenStr*>(result_stack.pop());
    //             // cout << "this should be the key!?" << *key << endl;
    //             field = static_cast<TokenStr*>(result_stack.pop());
    //         // }
    //         string keyStr = key->getTokenStr();
    //         // cout << "this should be the field!?" << *field << endl;
    //         string fieldStr = field->getTokenStr();
    //         // cout << "fieldstr" << fieldStr << endl;
    //         Relational* rel = static_cast<Relational*>(popped);
    //         ResultSet* rs = rel->evaluate(v,fields,fieldStr,keyStr);
    //         cout << "pushing into result stack" << endl;
    //         result_stack.push(rs);
    //     }break;
    //     case LOGICALOP:{
    //         ResultSet* rhs;
    //         ResultSet* lhs;
    //         // while(!result_stack.empty()){
    //             cout << "~~~~~~~~~~RESULT POP LOGI x2~~~~~~~~~" << endl;
    //             // cout << "we are using an logical operator" << endl;
    //             rhs = static_cast<ResultSet*>(result_stack.pop());
    //             // cout << "this should be the key!?" << *key << endl;
    //             lhs = static_cast<ResultSet*>(result_stack.pop());
    //         // }
    //         vectorlong r = rhs->get_result();
    //         // cout << "this should be the field!?" << *field << endl;
    //         vectorlong l = lhs->get_result();
    //         // cout << "fieldstr" << fieldStr << endl;
    //         Logical* rel = static_cast<Logical*>(popped);
    //         // cout << "CALL EVAL" << endl;
    //         cout << "pushing into result stack" << endl;
    //         ResultSet* rs = rel->evaluate(v,fields,l,r);
    //         result_stack.push(rs);
    //     }break;
    //     default:
    //         break;
    //     }
    // }
    
   
    ResultSet* rs = static_cast<ResultSet*>(result_stack.pop());
    cout << "rs = " << rs->get_result() << endl;

    //  for(int i = 0; i < deletethis.size(); i++) {
    //     cout << "we are deleting this " << deletethis[i] << endl;
    //     delete deletethis[i];
    // }
    return *rs; //this will be the only evaluated condition with everything included with logical operators
}
