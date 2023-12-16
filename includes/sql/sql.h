#ifndef SQL_H
#define SQL_H
#include <iostream>
#include "../table/table.h"
#include "../parser/parser.h"

class SQL
{
    public:
        SQL();

        Table command(string s);
        vectorlong select_recnos();

    private:
        //table
        Table _table;
        //parser
        Parser _parser;
        //table names vector
        vectorstr tn;
        mmap_ss _command;
};

#endif /* SQL_H */
