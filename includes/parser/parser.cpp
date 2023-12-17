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
    if(!_in_q.empty())
        _in_q.clear();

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
            // cout << "token = " << hold << endl;
            _in_q.push_back(hold);
        }
        // else if(t.type_string()!="SPACE" && t.type_string()!="PUNC")
        // {
        //     hold = t.token_str();
        //     cout << "NOT AN ALPHA TOKEN = " << hold << endl;
        //     _in_q.push_back(hold);
        // }
    }

    
    // make adjacency table.
    make_table();

    // build keyword list.
    build_keyword_list();

    // calls get_parser_tree and reset fail flag.
    flag = get_parser_tree();
}
void Parser::set_string(const string& str){
   strcpy(_buffer, str.c_str());
    if(!_in_q.empty())
        _in_q.clear();

    STokenizer stk(_buffer);
    TokenT t;
    string hold;

    // tokenize input buffer into input queue.
    while(stk.more()){
        TokenT t;
        stk >> t;
        string hold;
        // if it is string, then erase the "" at begin and end.
        if(t.type_string()=="ALPHA"){
            hold = t.token_str();
            // cout << "token = " << hold << endl;
            _in_q.push_back(hold);
        }else if(t.type_string() == "OPERATOR" || t.token_str() == "*" || t.token_str() == ")" || t.token_str() == "(" || t.type_string() == "NUMBER"){
            hold = t.token_str();
            // cout << "OPERATOR OR STAR " << endl;
            _in_q.push_back(hold);
        }
        else if(t.type_string()!="SPACE" && t.type_string()!="PUNC" && t.type_string()!="UNKNOWN")
        {
            hold = t.token_str();
            cout << "hold token type = " << t.token_str() << endl;
            cout << "NOT AN ALPHA TOKEN" << hold << endl;
            _in_q.push_back(hold);
        }
    }

    // make adjacency table.
    make_table();

    // build keyword list.
    build_keyword_list();

    // calls get_parser_tree and reset fail flag.
    flag = get_parser_tree();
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
    bool debug = false;
     if(!_parse.empty()){
        _parse.clear();
     }
    int state = 0;
    int column;
    string yes = "yes";
    //cout<<"input queue is "<<input_queue<<endl;
    for(int i=0; i<_in_q.size(); i++)
    {
        column = get_column(_in_q[i]);
        if(debug){
        cout << "state = " << state << endl;
        cout << "column = " << column << endl;
        cout << "value that got column = " << _in_q[i] << endl;
        }
        if(_table[state][column] != -1)
        {
            switch(state){
                case 0://
                {   
                    if (debug)
                    cout << "we are adding a command " << endl;
                    
                    _parse["command"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 1:
                {
                    if (debug)
                    cout << "checking if column is from table or into "<< endl;
                    if(column==FROM || column==TABLE || column==INTO)
                    {
                        if (debug)
                        cout << "it is one of them so we areren't inserting into fields" << endl;
                        state=_table[state][column];
                        break;
                    }
                    if (debug)
                    cout << "adding to fields " << endl;
                    _parse["fields"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 2:
                {
                    if (debug)
                    cout << "adding to cols " << endl;
                    _parse["cols"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 3:
                {
                    if (debug)
                    cout << "adding table name " << endl;
                    _parse["table_name"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 4:
                {
                    if (debug)
                    cout << "if where then add yes, fields, cols and values and condition are getting ignored " << endl;
                    if(column==WHERE)
                    {
                        if (debug)
                        cout << "We are the WHERE case" << endl;
                        _parse["where"]+=yes;
                        state=_table[state][column];
                        break;
                    }
                    else if(column==FIELDS)
                    {
                        if (debug)
                        cout << "case 4, field case " << endl;
                        _parse["cols"];
                        if (debug)
                        cout << "parse[cols]" << _parse["cols"] << endl;
                        state=_table[state][column];
                        break;
                    }
                    else if(column==VALUES)
                    {
                        if (debug)
                        cout << "case 4, values case" << endl;
                        _parse["values"];
                        state=_table[state][column];
                        break;
                    }
                    else if(column==SYM)
                    {
                        if (debug)
                        cout << "sym case for case 4 " << endl;
                        _parse["condition"];
                        state=_table[state][column];
                        break;
                    }
                }
                case 5:
                {   
                    if (debug)
                    cout << "we are adding to conditions " << endl;
                    _parse["condition"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                case 6:
                {
                    if (debug)
                    cout << "we adding to values " << endl;
                    _parse["values"]+=_in_q[i];
                    state=_table[state][column];
                    break;
                }
                default:
                {
                    if (debug)
                    cout << "getting new state, (none of the cases were caught with this one)" << endl;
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