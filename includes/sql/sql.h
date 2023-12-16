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
        // Table t;
        //parser
        Parser p;
        //table names vector
        vectorstr tn;
};

#endif /* SQL_H */
