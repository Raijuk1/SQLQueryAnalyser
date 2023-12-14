#ifndef FTOKENIZE_H
#define FTOKENIZE_H
#include <iostream>
#include <fstream>
#include "stokenize.h"
using namespace std;

class FTokenizer
{
public:
    const int MAX_BLOCK = MAX_BUFFER;
    FTokenizer(char* fname);
    ~FTokenizer();
    TokenT next_token();
    bool more();        //returns the current value of _more
    int pos();          //returns the value of _pos
    int block_pos();     //returns the value of _blockPos
    friend FTokenizer& operator >> (FTokenizer& f, TokenT& t);
private:
    bool get_new_block(){
        //opens file
        // _f.open(file_name);
        // if (_f.fail()){
        //     cout<<"failed opening the file: "<<endl;
        //     exit(1);
        // }

        char temp[MAX_BUFFER+1];
        _f.read(temp,MAX_BUFFER);

        int size = _f.gcount();
        if(size == 0){
            cout << "*** END OF FILE ***" << endl;
            _more = false;
            return false;
        }
        _pos += size;

        temp[size] = '\0';
        _stk.set_string(temp);
        // _f.close();

        return true;
    } //gets the new block from the file
    std::ifstream _f;   //file being tokenized
    STokenizer _stk;     //The STokenizer object to tokenize current block
    int _pos;           //Current position in the file
    int _blockPos;      //Current position in the current block(irrelevant not doing)
    bool _more;         //false if last token of the last block
                        //  has been processed and now we are at
                        //  the end of the last block.
};

#endif /* FTOKENIZE_H */
