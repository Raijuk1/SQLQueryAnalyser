#ifndef STOKENIZE_H
#define STOKENIZE_H
#include <iostream>
#include "state_machine_functions.h"
#include "constants.h"
#include "token.h"
#include <cstring>
using namespace std;

class STokenizer
{
public:
    STokenizer();
    STokenizer(char str[]);
    bool done();            //true: there are no more tokens
    bool more();            //true: there are more tokens
    //

    //---------------
    //extract one token (very similar to the way cin >> works)
    friend STokenizer& operator >> (STokenizer& s, TokenT& t);

    //set a new string as the input string
    void set_string(char str[]);

private:
    //create table for all the tokens we will recognize
    //                      (e.g. doubles, words, etc.)
    void make_table(int _table[][MAX_COLUMNS]){
        init_table(_table);

        mark_fail(_table,0);
        mark_success(_table,1);
        mark_success(_table,START_ALPHA);
        mark_success(_table,2);
        mark_success(_table,START_OPERATOR);
        mark_success(_table,START_PUNC);
        mark_success(_table,START_SPACES);
        mark_fail(_table,START_SPACES+1);//5 
        mark_fail(_table,3);
        mark_fail(_table,START_PUNC+1);
        mark_fail(_table,START_ALPHA+1);
        mark_fail(_table,START_OPERATOR+2);
        // mark_success(_)
        mark_cells(0,_table,ALFA,START_ALPHA);
        mark_cells(START_ALPHA,_table,ALFA,START_ALPHA);
        // mark_cells(START_ALPHA+1,_table,ALFA,START_ALPHA+1);
        mark_cells(0,_table,DIGITS,1);
        mark_cells(1,_table,DIGITS,1);
        mark_cells(0,_table,OPERATORS,START_OPERATOR);
        mark_cells(0,_table,SPACES,START_SPACES);
        mark_cells(0,_table,PUNC,START_PUNC);
        mark_cell(1,_table,'.',START_PUNC+1);
        mark_cells(START_PUNC+1,_table,DIGITS,2);
        mark_cells(2,_table,DIGITS,2);
        mark_cells(START_OPERATOR,_table,OPERATORS,START_OPERATOR);
        // mark_success(_table,1);
        // mark_fail(_table,2);
        // mark_success(_table,3);
        
        // mark_cells(0,_table,DIGITS,1);
        // mark_cells(0,_table,SPACES,4);

        //for a b a tokens
        // mark_success(_table,1);
        // mark_fail(_table,2);
        // mark_success(_table,3);

        // mark_cell(0,_table,'a',1);
        // mark_cell(0,_table,'b',2);
        // mark_cell(1,_table,'b',2);
        // mark_cell(1,_table,'a',1);
        // mark_cell(2,_table,'a',3);
        // mark_cell(3,_table,'a',3);

    }

    //extract the longest string that match
    //     one of the acceptable token types
    bool get_token(int& start_state, string& token){
        /*
        more simplified version of what i had last year

        */
        // cout << "entering get token" << endl;

        int last_success = -1;
        int state = start_state;
        int starting_pos = _pos;
        token = "";

        // cout << "state = " << state << endl;
        // cout << "_pos = " << _pos << endl;

        while((state != -1) && (_pos < (strlen(_buffer)))){
            state = _table[state][_buffer[_pos]];

            // cout << "state in while loop = " << state << endl;

            if(state != -1 && is_success(_table,state)){
                last_success = _pos;
                start_state = state;
    
                // cout << "current pos is a success state " << last_success << endl;
                // cout << "the success state" << start_state << endl;
            }
            _pos++;
        }
        
        // cout << "size of _buffer " << strlen(_buffer) << endl;
        // cout << "_pos = " << _pos << endl;
        // if (_pos == strlen(_buffer) + 1){
        //     cout << "we are outside the length of the buffer string" << endl;
        //     _done = true; 
        // }

        if(last_success != -1){
            // cout << "out of loop and token has been found and making a token" << endl;
            token = string(_buffer + starting_pos, (last_success+1) - starting_pos);
            // cout << "token = " << token << endl;
            // cout << "last_success " << last_success << endl;
            _pos = last_success;
            _pos++;
            return true;
        }
        
        /*
        ig if i want to i can check if doen here with a new bool private variable
        
        */
       _pos = starting_pos;
    //    _pos++;
        return false;
    }
    //---------------------------------
    char _buffer[MAX_BUFFER + 1];       //input string
    int _pos;                       //current position in the string
    static int _table[MAX_ROWS][MAX_COLUMNS];
    bool _done;
};  

#endif /* STOKENIZE_H */
