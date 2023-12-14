#include "ftokenize.h"

FTokenizer::FTokenizer(char* fname){
    _f.open(fname);

    if (_f.fail()){
        cout<<"failed opening the file: "<<endl;
        exit(1);
    }

    get_new_block();
}

FTokenizer::~FTokenizer(){
    _f.close();
}
TokenT FTokenizer::next_token(){
    TokenT t;
    if(_stk.done()){
        get_new_block();
    }else{
        _stk >> t;
    }
    return t;
}
bool FTokenizer::more(){
    return _more;
}        //returns the current value of _more
int FTokenizer::pos(){
    return _pos;
}          //returns the value of _pos
int FTokenizer::block_pos(){
    return _blockPos;
}     //returns the value of _blockPos
FTokenizer& operator >> (FTokenizer& f, TokenT& t){
    t = f.next_token();
    return f;
}