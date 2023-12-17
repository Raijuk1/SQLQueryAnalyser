#ifndef SQL_H
#define SQL_H
#include <iostream>
#include "../table/table.h"
#include "../parser/parser.h"

class SQL
{
    public:
        SQL();

        Table command(const string& s);
        vectorlong select_recnos();

    private:
        //table
        Table _table;
        //parser
        Parser _parser;
        //stores pareser mmap you get from command
        mmap_ss _command;

        //all possible parser mmap values 
        string _tableName;
        vectorstr _values;
        vectorstr _fields;
        vectorstr _commandlist;
        string curCommand; 
        string _where;
        vectorstr _condition;

        Table run_command(const string& s);
};

#endif /* SQL_H */
