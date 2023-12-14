#ifndef TABLE_H
#define TABLE_H
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <cassert>
#include <cstring>
#include <algorithm>

#include "../binary_files/file_record.h"
#include "../binary_files/utilities.h"

#include "../queue/MyQueue.h"

#include "typedefs.h"

#include "../rpn/rpn.h"
#include "../shunting_yard/shunting_yard.h"

#include "../bplustree/multimap.h"

using namespace std;


class Table{

    public:
    Table();
    Table(string name, vectorstr fields);
    Table(string table_name);

    void insert_into(vectorstr);

    Table select(vectorstr fields, string field, string op, string value);//calls vectorstr select
    Table select(vectorstr& fields);//
    Table select(const vectorstr& fields, Queue<Token*> post);//rpn
    Table select(const vectorstr& fields, vectorstr& str);// calls post ^
    Table select_all();//calls fields
    vectorlong select_recnos();

    void set_fields(vectorstr fieldnames);
    vectorstr get_fields();

    void reindex(vectorstr fields, long index);
    friend ostream& operator<<(ostream& outs, Table print_me);

    private:
    string table_name;
    vectorstr table_fields;
    vectorlong recnos;
    vector<mmap_sl>_indicies;
    map_sl field_order;
    static long serial;
    long last_recno;
    bool empty;
    FileRecord record;
};

#endif /* TABLE_H */
