#include "stokenize.h"

int STokenizer::_table[MAX_ROWS][MAX_COLUMNS];


STokenizer::STokenizer():_pos(0){
    _buffer[0] = '\0';
    make_table(_table);

}
STokenizer::STokenizer(char str[]){
    set_string(str);
    make_table(_table);
}
bool STokenizer::done(){
    return (_pos == (strlen(_buffer) + 1));
    // return _done;
}            //true: there are no more tokens
bool STokenizer::more(){
    return !done();
}            //true: there are more tokens
//

//---------------
//extract one token (very similar to the way cin >> works)
STokenizer& operator >> (STokenizer& s, TokenT& t){
    string tok;
    int state = 0;
    if(s._buffer[s._pos] == '\0'){
        s._done = true;
    }

    if(strlen(s._buffer) == 0)
        t = TokenT();

    if(s.get_token(state,tok)){
        // cout << "state in >> op "<< state << endl;
        if(state >= START_DOUBLE && state < START_SPACES){
            t = TokenT(tok,TOKEN_NUMBER);
        }else if(state >= START_SPACES && state < START_ALPHA){
            t = TokenT(tok,TOKEN_SPACE);
        }else if(state >= START_ALPHA && state < START_PUNC){
            t = TokenT(tok,TOKEN_ALPHA);
        }else if(state >= START_PUNC && state < START_OPERATOR){
            t = TokenT(tok,TOKEN_PUNC);
        }else if(state >= START_OPERATOR && state < 21){
            t = TokenT(tok,TOKEN_OPERATOR);
        }
    }else{
        // cout << "state in >> op "<< state << endl;
        // cout << "buffer size" << strlen(s._buffer) << endl;
        // cout << "s._pos" << s._pos << endl;
        if(s._pos == (strlen(s._buffer)+1)){
            // t = Token("END" , TOKEN_END);
            t = TokenT(tok , TOKEN_END);
        }else{
            tok = s._buffer[s._pos];
            t = TokenT(tok,TOKEN_UNKNOWN);
            s._pos++;
        }
    }

    // cout << "current token" << t << "token type" << t.type_string() << endl;
    return s;
}

//set a new string as the input string
void STokenizer::set_string(char str[]){
    strcpy(_buffer,str);
    _pos = 0;
}