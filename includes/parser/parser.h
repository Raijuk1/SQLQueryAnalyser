#ifndef PARSER_H
#define PARSER_H
#include <cmath>
#include <iostream>
#include <iostream>
#include <iomanip>
#include <string>
#include "../../includes/queue/MyQueue.h"
#include "../../includes/table/typedefs.h"
#include "../../includes/bplustree/map.h"
#include "../../includes/bplustree/multimap.h"
#include "../../includes/tokenizer/stokenize.h"
#include "../../includes/table/table.h"
using namespace std;

class Parser{
    public:
    Parser();
    Parser(const char* cstr);
    Parser(const string str);
    
    void set_string(const char*& cstr);
    void set_string(const string& str);

    void make_table();
    void build_keyword_list();
    bool get_parser_tree();
    long get_column(string str);
    bool success();
    mmap_ss parse_tree(){return _parse;}
    // void print_lookup();


    private:
    Map<string,long> keywords;
    mmap_ss _parse;
    bool flag;
    vectorstr _in_q;

    static int _table[MAX_ROWS][MAX_COLUMNS];
    char _buffer[MAX_BUFFER+1];
    enum Keys{
            ZERO,
            SELECT,
            FROM,
            STAR,
            SYM,
            WHERE,
            INTO,
            INSERT,
            MAKE,
            TABLE,
            VALUES,
            FIELDS,
            RELATIONAL,
            LOGICAL,
            PAREN,
            UNKNOWN,
            };
};

#endif /* PARSER_H */
