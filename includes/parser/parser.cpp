#include "parser.h"

int Parser::_table[MAX_ROWS][MAX_COLUMNS];

Parser::Parser():flag(false){
    make_table();
    build_keyword_list();
}

Parser::Parser(const char* cstr):Parser(){
    set_string(cstr);
}
Parser::Parser(string str):Parser(){
    set_string(str);
}   

void Parser::set_string(const char*& cstr){
    strcpy(_buffer, cstr);


    STokenizer stk(_buffer);
    TokenT t;
    string hold;

    // tokenize input buffer into input queue.
    while(stk.more()){
        TokenT t;
        stk >> t;
        // if it is string, then erase the "" at begin and end.
        if(t.type_string()=="ALPHA"){
            hold = t.token_str();
            _in_q.push_back(hold);
        }
        else if(t.type_string()!="SPACE" && t.type_string()!="PUNC")
        {
            _in_q.push_back(t.token_str());
        }
    }

    // make adjacency table.
    make_table();

    // build keyword list.
    build_keyword_list();

    // calls get_parser_tree and reset fail flag.
    flag = get_parser_tree();
}
void Parser::set_string(const string& str){
   set_string(str.c_str());
}

void Parser::make_table(){
    init_table(_table);
    mark_fail(_table,0);
    mark_fail(_table,1);
    mark_fail(_table,3);
    // table name stage
    mark_success(_table,4);
    // field names stage
    mark_success(_table,2);
    // field values stage
    mark_success(_table,6);
    // conditions stage
    mark_success(_table,5);

    // stage 1 is Command: Select, Make and Insert
    mark_cell(0,_table,SELECT,1);
    mark_cell(0,_table,MAKE,1);
    mark_cell(0,_table,INSERT,1);

    // stage 3 is the preposition: into, from, OR pronoun: table （not the table name).
    mark_cell(1,_table,TABLE,3);
    mark_cell(1,_table,INTO,3);
    // stage 1 + SYM = field names
    mark_cell(1,_table,SYM,1);
    mark_cell(1,_table,STAR,1);
    mark_cell(1,_table,FROM,3);
    // stage 3 + SYM = table name.
    mark_cell(3,_table,SYM,4);
    mark_cell(4,_table,SYM,4);
    // stage 4 (table name) + where = ready to get the condition
    mark_cell(4,_table,WHERE,5);
    //stage 4 + values = pronoun: values (not the actual value)
    mark_cell(4,_table,VALUES,6);
    // stage 4 (table name) + fields = pronoun: fields (not field names)
    mark_cell(4,_table,FIELDS,2);
    // stage 2 (fields) + symbol = field names
    mark_cell(2,_table,SYM,2);
    // stage 6 (pronoun: value) + Symbol = actual value
    mark_cell(6,_table,SYM,6);
    // stage 5 (where) + Symbol = condition
    mark_cell(5,_table,SYM,5);
}
void Parser::build_keyword_list(){
    keywords.insert("select", SELECT);
    keywords.insert("from", FROM);
    keywords.insert("*", STAR);
    keywords.insert("where", WHERE);
    keywords.insert("make", MAKE);
    keywords.insert("into", INTO);
    keywords.insert("insert", INSERT);
    keywords.insert("table", TABLE);
    keywords.insert("values", VALUES);
    keywords.insert("fields", FIELDS);
     
}
long Parser::get_column(string str){
    bool flag;
    flag =keywords.contains(str);
    if(flag){
        return keywords[str];
    }
    else{
        return SYM;
    }
}
bool Parser::success(){
    return flag;
}
bool Parser::get_parser_tree(){
     
    int state = 0;
    int column;
    string yes = "yes";
    //cout<<"input queue is "<<input_queue<<endl;
    for(int i=0; i<_in_q.size(); i++)
    {
        column = get_column(_in_q[i]);
        if(_table[state][column] != -1)
        {
            switch(state){
                case 0:
                {
                    _parse["command"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 1:
                {
                    if(column==FROM || column==TABLE || column==INTO)
                    {
                        state=_table[state][column];
                        break;
                    }
                    _parse["fields"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 2:
                {
                    _parse["cols"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 3:
                {
                    _parse["table_name"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 4:
                {
                    if(column==WHERE)
                    {
                        _parse["where"]+=yes;
                        state=_table[state][column];
                        break;
                    }
                    else if(column==FIELDS)
                    {
                        _parse["cols"];
                        state=_table[state][column];
                        break;
                    }
                    else if(column==VALUES)
                    {
                        _parse["values"];
                        state=_table[state][column];
                        break;
                    }
                    else if(column==SYM)
                    {
                        _parse["condition"];
                        state=_table[state][column];
                        break;
                    }
                }
                case 5:
                {
                    _parse["condition"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 6:
                {
                    _parse["values"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                default:
                {
                    state=_table[state][column];
                    break;
                }  
            }
        }
    }
    if(_table[state][0] == 1){
        return true;
    }
    else
    {
        _parse.clear();
        return false;
    }
}

// void Parser::print_lookup(){

// }