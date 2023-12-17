#include "sql.h"

SQL::SQL(){}

Table SQL::command(const string& s){
    //parser s
    cout << "PARSE THE STRING" << endl;
    _parser.set_string(s);

    cout << "create the command mm from PARSE" << endl;
    _command = _parser.parse_tree();
    
    cout << "run the command " << endl;
    _table = run_command(s);

    return _table;
   
}

vectorlong SQL::select_recnos(){
    return _table.select_recnos();
}

Table SQL::run_command(const string& s)
{
    Table t;
//    curCommand = _command["command"][0];
//     cout << "command =" << curCommand << endl;
//    _tableName = _command["table_name"][0];
//     cout << "tablename =" << _tableName << endl;
//     // _where = _command["where"][0];
//     // _condition = _command["condition"];
//    if(curCommand == "make" || curCommand == "create" ){
//     _fields = _command["cols"];
//     cout << "the fields = " << _fields << endl;
//         t = Table(_tableName,_fields);
//    }else if (curCommand == "insert"){
//         t = Table(_tableName);
//         _values = _command["values"];
//         cout << "values are " << _values << endl;
//         t.insert_into(_values);
//    }else if (curCommand == "select"){
//         t = Table(_tableName);
//         if(_where == "yes"){
//             _condition = _command["condition"];
//             _fields = _command["fields"];
//             cout << "condition = " << _condition << endl;
//             cout << "fields = " << _fields << endl;
//             t.select(_fields,_condition);
//         }else{
//             t.select(_fields);
//         }
//    }
    cout << "command =" << curCommand << endl;
   _tableName = _command["table_name"][0];
    cout << "tablename =" << _tableName << endl;
   _fields = _command["cols"];
   cout << "the fields = " << _fields << endl;
    // _where = _command["where"][0];
    // _condition = _command["condition"];
   if(curCommand == "make" || curCommand == "create" ){
        t = Table(_tableName,_fields);
   }else if (curCommand == "insert"){
        t = Table(_tableName);
        t.insert_into(_command["values"]);
   }else if (curCommand == "select"){
        t = Table(_tableName);
        if(_where == "yes"){
            t.select(_fields,_condition);
        }else{
            t.select(_fields);
        }
   }
   return t;
}
