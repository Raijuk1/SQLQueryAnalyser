#include "operator.h"
#include <cmath>

Operator::Operator(){}

Operator::Operator(string tok){
    _op = tok;
    _prec = prec();//this might be really bad
}
int Operator::prec(){
    //PEMDAS
    /*
    P = parenthesis(their own class) special lvl
    E = exponents lvl 2
    MD = mult and division lvl 1
    AS = addition and subtraction lvl 0
    */
    if(_op == "*" || _op == "/"){
        _prec = 2;
    }
    else if(_op == "+" || _op == "-"){
        _prec = 1;
    }
    else if(_op == "^"){
        _prec = 3;
    }else{
        _prec = -1;
    }
    return _prec;
}
void Operator::print(ostream& outs) const{
    outs << _op;
}

ostream& operator<<(ostream& outs, const Operator& op){
    op.print(outs);
    return outs;
}
  
string Operator::getOp(){
    return _op;
}

// double Operator::evaluate(double num1, double num2){
//     double prod;
    
//     if(_op == "^"){
//         prod = pow(num1,num2);
//     }else if(_op == "*"){
//         prod = num1 * num2;
//     }else if(_op == "/"){
//         prod = num1 / num2;
//     }else if(_op == "+"){
//         prod = num1 + num2;
//     }else if(_op == "-"){
//         prod = num1 - num2;
//     }
//     //probably wrong
//     return prod;
// }

// vectorstr Operator::evaluate(string tok1, string tok2){
//     return vectorstr;
// }
