#include "shunting_yard.h"

using namespace std;

ShuntingYard::ShuntingYard(){}

ShuntingYard::ShuntingYard(Queue<Token*> infix){
    _in = infix;
}

Queue<Token*> ShuntingYard::postfix(){
    return postfix(_in);
}
Queue<Token*> ShuntingYard::postfix(Queue<Token*> infix){

    Stack<Token*> op_stack;
    Queue<Token*> post;
    
    while(!infix.empty()){
        Token* popped = infix.pop();
        // cout << "what we popped " << *popped << endl; 
        // cout << "popped type" << popped->TypeOf() << endl;
        switch (popped->TypeOf())
        {
        case TOKENSTR:{
            // cout << "pushing into post queue" << endl;
            post.push(popped);
        }break;
        case LOGICALOP:{
            if(!op_stack.empty()){
                if(op_stack.top()->TypeOf() != LPAREN){//If Lparen is in the operator stack
                    Operator* prec_check = static_cast<Operator*>(popped);
                    int prec_pop = prec_check->prec();
                    Operator* top_holder = static_cast<Operator*>(op_stack.top());
                    int top_prec = top_holder->prec();
                    while(top_prec >= prec_pop){//checking top prec compared to current prec
                        post.push(op_stack.pop());
                        if(!op_stack.empty()){
                          if(op_stack.top()->TypeOf() != LPAREN){
                            top_holder = static_cast<Operator*>(op_stack.top());//updates top and loops again to check if top is greater or equal
                            top_prec = top_holder->prec();
                          }else{
                            top_prec = 0;
                          }
                        }else{
                          top_prec = 0;
                        }
                    }
                    // cout << "pushing into op stack" << endl;
                    op_stack.push(popped);
                    // cout << "what's in post rn:OP_STACK NOT EMPTY LPAREN NOT ONTOP";
                    // post.print_pointers();
                    // cout  << endl << endl;   
                }else{
                    // cout << "pushing into op stack" << endl;
                    op_stack.push(popped);
                    // cout << "what's in post rn:OPERATORS into OPSTACK LPAREN ON TOP";
                    // post.print_pointers();
                    // cout << endl << endl;   
                }
            }else{
                // cout << "pushing into op stack" << endl;
                op_stack.push(popped);//pushes operator into stack
                // cout << "what's in post rn:OP_STACK EMPTY OPSTACK PUSH ::";
                // post.print_pointers();
                // cout << endl << endl;        
            }        
    
        }break;
        case RELATIONALOP:{
            if(!op_stack.empty()){//if opstack not empty check prec of top
                if(op_stack.top()->TypeOf() != LPAREN){//If Lparen is in the operator stack
                    Operator* prec_check = static_cast<Operator*>(popped);
                    int pop_prec = prec_check->prec();
                    Operator* top_holder = static_cast<Operator*>(op_stack.top());
                    int top_prec = top_holder->prec();
                    while(top_prec >= pop_prec){//checking top prec compared to current prec
                        post.push(op_stack.pop());
                        if(!op_stack.empty()){
                          if(op_stack.top()->TypeOf() != LPAREN){
                            top_holder = static_cast<Operator*>(op_stack.top());//updates top and loops again to check if top is greater or equal
                            top_prec = top_holder->prec();
                          }else{
                            top_prec = 0;
                          }
                        }else{
                          top_prec = 0;
                        }
                    }
                    op_stack.push(popped);
                    // cout << "what's in post rn:OP_STACK NOT EMPTY LPAREN NOT ONTOP";
                    // post.print_pointers();
                    // cout  << endl << endl;   
                }else{
                    op_stack.push(popped);
                    // cout << "what's in post rn:OPERATORS into OPSTACK LPAREN ON TOP";
                    // post.print_pointers();
                    // cout << endl << endl;   
                }
            }else{
                // cout << "pushing into op stack" << endl;
                op_stack.push(popped);//pushes operator into stack
                // cout << "what's in post rn:OP_STACK EMPTY OPSTACK PUSH ::";
                // post.print_pointers();
                // cout << endl << endl;        
            }        
        }break;
        // case OPERATOR:{
        //     if(!op_stack.empty()){//if opstack not empty check prec of top
        //         if(op_stack.top()->TypeOf() != LPAREN){//If Lparen is in the operator stack
        //             Operator* prec_check = static_cast<Operator*>(popped);
        //             int prec_pop = prec_check->prec();
        //             Operator* top_holder = static_cast<Operator*>(op_stack.top());
        //             int top_prec = top_holder->prec();
        //             while(top_prec >= prec_pop){//checking top prec compared to current prec
        //                 post.push(op_stack.pop());
        //                 if(!op_stack.empty()){
        //                   if(op_stack.top()->TypeOf() != LPAREN){
        //                     top_holder = static_cast<Operator*>(op_stack.top());//updates top and loops again to check if top is greater or equal
        //                     top_prec = top_holder->prec();
        //                   }else{
        //                     top_prec = 0;
        //                   }
        //                 }else{
        //                   top_prec = 0;
        //                 }
        //             }
        //             op_stack.push(popped);
        //             // cout << "what's in post rn:OP_STACK NOT EMPTY LPAREN NOT ONTOP";
        //             // post.print_pointers();
        //             // cout  << endl << endl;   
        //         }else{
        //             op_stack.push(popped);
        //             // cout << "what's in post rn:OPERATORS into OPSTACK LPAREN ON TOP";
        //             // post.print_pointers();
        //             // cout << endl << endl;   
        //         }
        //     }else{
        //         op_stack.push(popped);//pushes operator into stack
        //         // cout << "what's in post rn:OP_STACK EMPTY OPSTACK PUSH ::";
        //         // post.print_pointers();
        //         // cout << endl << endl;        
        //     }        
        // }break;
        case LPAREN:{
            op_stack.push(popped);
        }break;
        case RPAREN:{
             Token* op_top = op_stack.top();
            while(op_top->TypeOf() != LPAREN){
                post.push(op_stack.pop());
                op_top = op_stack.top();
            }
            Token* leftparen_holder = op_stack.pop();
            delete leftparen_holder;
            delete popped;
            /*
            popped -> )
            op_stack {*(-}
            post {356+X}
            
            */
        
        }break;
        }

    }
    while(!op_stack.empty()){
        post.push(op_stack.pop());
    }
    return post;
}
/*
3*5+3= 18
3 -> post 
* ->opstack
5 -> post
+ -> check top * >= +
pop * -> post 
+ -> opstack
num to opstack-> 
after infix q is empty
dump all of opstack into post q


3*(5+6-X)/9

356+X-*9/



*/
    
void ShuntingYard::print(ostream& outs)const{
    outs << _in;
}

void ShuntingYard::infix(Queue<Token*> infix){
    _in = infix;
}
