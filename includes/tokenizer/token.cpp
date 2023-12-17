#include "token.h"

TokenT::TokenT(){

}
TokenT::TokenT(string str, int type):_type(type),_token(str){

}
ostream& operator <<(ostream& outs, const TokenT& t){
    outs << "|" << t.token_str() << "|" << endl;
    return outs;
}
int TokenT::type() const{
    return _type;
}
string TokenT::type_string() const{
    switch (_type)
    {
    case 1:
        return "NUMBER";

        break;
    case 2:
        return "ALPHA";

        break;
    case 3:
        return "SPACE";

        break;
    case 4:
        return "OPERATOR";

        break;
    case 5:
        return "PUNC";

        break;
    // case 6:
    //     return "STAR";
    default:
        return "UNKNOWN";
        break;
    }
}
string TokenT::token_str() const{
    return _token;
}