#ifndef RESULTSET_H
#define RESULTSET_H
#include "universal.h"
#include "constants.h"
class ResultSet : public Token{
public:
    ResultSet(){}
    ResultSet(vectorlong token){
        result = token;
    }
    friend ostream& operator<<(ostream& outs, const ResultSet& token){
        token.print(outs);
        return outs;
    }
    void print(ostream& outs=cout) const{
        for(int i = 0; i < result.size(); i++){
            outs << result[i] << "|" ;
        }
    }
    TOKEN_TYPES TypeOf(){return RESULT;}
    vectorlong get_result(){return result;}
    string get_token(){
        string s;
        for(int i = 0; i < result.size(); i++){
            s += to_string(result[i]);
        }
    }

private:
    vectorlong result;
};
#endif /* RESULTSET_H */
