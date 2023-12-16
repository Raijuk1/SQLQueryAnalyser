#include "sql.h"

SQL::SQL(){}

Table SQL::command(string s){
    //parser s
    _parser.set_string(s);

    return Table();
    //I get parse tree
    //
}

vectorlong SQL::select_recnos(){
    
}