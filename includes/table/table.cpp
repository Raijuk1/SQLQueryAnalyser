#include "table.h"

long Table::serial = 0;

Table::Table() {

}

Table::Table(string name, vectorstr field_names) {
    fstream f;
    table_name = name;
    empty = true;
    last_recno = 0;

    //binary file
    // cout << "creating bin file" << endl;
    string file_name = name + ".bin";
    open_fileW(f,file_name.c_str());
    f.close();

    // record = FileRecord(field_names);
    // record.write(f);
    // cout << "creating txt file" << endl;
    string txt_file = name + "_fields_" + ".txt";
    open_fileW(f,txt_file.c_str());

    // cout << "setting filerecord" << endl;
    record = FileRecord(field_names);
    record.write(f);
    f.close();
    // cout << "setting/initializing fields" << endl;
    set_fields(field_names);
    serial++;
}

Table::Table(string tableName){
    fstream f;
    table_name = tableName;
    last_recno = 0;

    string file_name = table_name + "_fields_" + ".txt";

    // cout << "creating table file " << endl;
    open_fileRW(f,file_name.c_str());
    int i = 0;

    long bytes = record.read(f,i);

    // cout << "setting row for insert " << endl;
    set_fields(record.get_record());
    f.close();

    // vectorstr fi = table_fields;

    // for(int i = 0; i < fi.size(); i++){
    //     cout << " fields " << fi[i];
    // }
    // cout << endl;

    string bin_file_name = table_name + ".bin";
    open_fileRW(f, bin_file_name.c_str());
    i = 0;
    bytes = record.read(f,i);
    // cout << "bytes" << bytes << endl;
    
    
   
    //inserting into the table
    while(bytes>0){

        reindex(record.get_record(),i);
        i++;
        bytes = record.read(f,i);
        last_recno++; 
    }
    last_recno--;
    f.close();
    serial++;
}


void Table::insert_into(vectorstr values) {
    fstream f;
    // cout << "opening file" << endl;
    open_fileRW(f,(table_name+".bin").c_str());

    record = FileRecord(values);
    long recno = record.write(f);
    // last_recno = recno;
    // for(int i=0; i<values.size(); i++){
    //         // int index = field_order[fields[i]];
    //         cout << "index = " << index << endl;
    //         cout<<"inserting: "<<values[i]<<endl;
    //         cout << "recno=" << recno << endl;
    //         _indicies[i].insert(values[i],recno);
    // }
    // cout<<"record num: "<<recno<<endl;
    // record.read(f, recno);
    // cout << record << endl;

    reindex(values, recno);
    empty = false;
    f.close();
    last_recno = recno;
}

Table Table::select(vectorstr fields, string field, string op, string value)
{
    // vectorstr r;
    // r.push_back(field);
    // r.push_back(op);
    // r.push_back(value);
    // return select(fields,r);
    recnos.clear();
    vectorlong rec;
    int field_index = field_order[field];
    cout << "field_index" << endl;
    if(op == "<"){
        // cout << " we are in < operator evalute " << endl;
        // cout << "field index = " << field_index << endl;
        mmap_sl::Iterator it = _indicies[field_index].lower_bound(value);
        mmap_sl::Iterator begin = _indicies[field_index].begin();
        // cout << "it before the loop " << *it << endl;
        // cout << "begin before loop " << *begin << endl;
        // cout << "table at that field" << table[field_index] << endl;
        while((*begin).key<(*it).key){
            // cout << " " <<  *begin << endl;
            int size = (*begin).value_list.size();
            for(int i = 0; i < size; i++){
                // cout << "size = " << size << endl;
                // cout << "inserting " << (*begin).value_list[i] << endl;
                rec.push_back((*begin).value_list[i]);
            }
            begin++;
        }
    
    }else if(op == ">"){
        // cout << " we are in > operator evalute " << endl;
        // cout << "field index = " << field_index << endl;
        // cout << "key " << k << endl;
        mmap_sl::Iterator it = _indicies[field_index].upper_bound(value);
        mmap_sl::Iterator end = _indicies[field_index].end();
        // cout << "it before the loop " << *it << endl;
        // cout << "table at that field" << table[field_index] << endl;
        while(it.exists()){
            // cout << "it = " << *it << endl;
            int size = (*it).value_list.size();

            for(int i = 0; i < size; i++){
                // cout << "size: " << size << endl;
                // cout << "inserting " << (*it).value_list[i];
                rec.push_back((*it).value_list[i]);
            }
            it++;
        }
    }else if(op == "<="){
        cout << " we are in <= operator evalute " << endl;
        mmap_sl::Iterator it = _indicies[field_index].lower_bound(value);
        mmap_sl::Iterator begin = _indicies[field_index].begin();
        while((*begin).key <= (*it).key){
            int size = (*begin).value_list.size();
            for(int i = 0; i < size; i++){
                rec.push_back((*begin).value_list[i]);
            }
            begin++;
        }
    }else if (op == ">="){
        // cout << " we are in >= operator evalute " << endl;

        mmap_sl::Iterator it = _indicies[field_index].lower_bound(value);
        mmap_sl::Iterator end = _indicies[field_index].end();
        while(it.exists()){
            int size = (*it).value_list.size();
            for(int i = 0; i < size; i++){
                rec.push_back((*it).value_list[i]);
            }
            it++;
        }
    }else if(op == "="){
        // cout << "this is our field string" << f << endl;
        // cout << "index of our fiend for our table vector " << field_index << endl;
        rec = _indicies[field_index][value];
        //  cout << "table[index] " << table[field_index] <<endl;
        // for(int i = 0; i < recnos.size(); i++) {
        //     cout << "" << recnos[i] << " " ;
        // }
        // cout << endl;
    }
    string select_table_name = table_name + "_select_" + to_string(serial);
    fstream f;
    FileRecord r;
    Table threet(select_table_name,fields);
    if(rec.size() != 0){
        open_fileRW(f,(table_name + ".bin").c_str());
        for(int i = 0; i < rec.size(); i++){
            r.read(f,rec[i]);
            vectorstr all_recno_data = r.get_record();
            
            // cout << "fields size " << fields.size();
            vectorstr selected_recno_data;
            for(int j = 0; j < fields.size(); j++){
                int index = field_order[fields[j]];
                // cout << "field order " << index << endl;
                selected_recno_data += all_recno_data[index];
                // cout << "the data being copied " << selected_recno_data[j] << endl;
            }
            threet.insert_into(selected_recno_data);
            recnos.push_back(rec[i]);
        }
    }

    return threet;
}

Table Table::select(vectorstr &fields){
    // clear the selected record numbers first.
    recnos.clear();
    fstream f;
    FileRecord r;
    // create a table called select.
    string name ="_select_table_";
    Table t(name,fields);
    // open the binary file
    string bin_name = table_name + ".bin";
    open_fileRW(f, bin_name.c_str());
    int i = 0;
    vector <string> record;
    // fill the information of the table into r. (one file record)
    // the bytes_read saved the bytes read. (one file record)
    long bytes_read = r.read(f, i); 
    // after the very last file record, there will be noting to read.
    // so, bytes_read will become zero.
    while (bytes_read > 0){
        // convert the one file record into vector of string and put them into record.
        record=r.get_record();
        // use variable content to store the values from each field.
        vector<string> content;
        // put the information into content field by field.
        for(int j=0; j<fields.size(); j++)
        {
            content+=record[field_order[fields[j]]];
        }
        // insert the content information into the table.
        t.insert_into(content);
        // store the selected record numbers.
        recnos.push_back(i);
        // update i and bytes_read to see is there more things to read.
        i++;
        bytes_read = r.read(f, i);
    }
    f.close();
    serial++;
    return t;
}

Table Table::select(const vectorstr &fields, Queue<Token *> post){    
    // fstream f;
    // Stack<Token*> result_stack;
    // Token* popped;
    // while(!post.empty()){// where rpn should be 
    //     cout << "======POP======" << endl;
    //     popped = post.pop();
    //     // cout << "this is what we popped " << *popped << endl;
    //     // cout << "popped type" << popped->TypeOf() << endl;
    //     switch (popped->TypeOf())
    //     {
    //     case TOKENSTR:{
    //         cout << "pushing into result stack" << endl;
    //         result_stack.push(popped);
    //     }break;
    //     case RELATIONALOP:{
    //         TokenStr* key;
    //         TokenStr* field;
    //         // while(!result_stack.empty()){
    //             cout << "~~~~~~~~~~RESULT POP RELA x2~~~~~~~~~" << endl;
    //             // cout << "we are using an relation op " << endl;
    //             key = static_cast<TokenStr*>(result_stack.pop());
    //             // cout << "this should be the key!?" << *key << endl;
    //             field = static_cast<TokenStr*>(result_stack.pop());
    //         // }
    //         string keyStr = key->getTokenStr();
    //         // cout << "this should be the field!?" << *field << endl;
    //         string fieldStr = field->getTokenStr();
    //         // cout << "fieldstr" << fieldStr << endl;
    //         Relational* rel = static_cast<Relational*>(popped);
    //         ResultSet* rs = rel->evaluate(_indicies,field_order,fieldStr,keyStr);
    //         cout << "pushing into result stack" << endl;
    //         result_stack.push(rs);
    //     }break;
    //     case LOGICALOP:{
    //         ResultSet* rhs;
    //         ResultSet* lhs;
    //         // while(!result_stack.empty()){
    //             cout << "~~~~~~~~~~RESULT POP LOGI x2~~~~~~~~~" << endl;
    //             // cout << "we are using an logical operator" << endl;
    //             rhs = static_cast<ResultSet*>(result_stack.pop());
    //             // cout << "this should be the key!?" << *key << endl;
    //             lhs = static_cast<ResultSet*>(result_stack.pop());
    //         // }
    //         vectorlong r = rhs->get_result();
    //         // cout << "this should be the field!?" << *field << endl;
    //         vectorlong l = lhs->get_result();
    //         // cout << "fieldstr" << fieldStr << endl;
    //         Logical* rel = static_cast<Logical*>(popped);
    //         // cout << "CALL EVAL" << endl;
    //         cout << "pushing into result stack" << endl;
    //         ResultSet* rs = rel->evaluate(_indicies,field_order,l,r);
    //         result_stack.push(rs);
    //     }break;
    //     default:
    //         break;
    //     }
    // }
    RPN rpn(post);
    fstream f;
    ResultSet final = (rpn(_indicies,field_order));
    // if(!result_stack.empty()){
        // cout << "``````````````~~~~~ RESULTSPOP" << endl;
        // final = static_cast<ResultSet*>(result_stack.pop());
    // }else{
        // return select_all();
    // }
    vectorlong selected_recnos = final.get_result();
    string select_table_name = table_name + "_select_" + to_string(serial);
    Table s_table(select_table_name,fields);
    FileRecord r;
    recnos.clear();
    open_fileRW(f,(table_name+".bin").c_str());
    if(selected_recnos.size() != 0){
        for(int i = 0; i < selected_recnos.size(); i++){
            
            // vectorstr temp = record.get_record();
            // cout << "selected_recnos " << selected_recnos[i] << endl;
            r.read(f,selected_recnos[i]);
            vectorstr all_recno_data = r.get_record();
            vector<string> last_three;
            
            // cout << "fields size " << fields.size();
            vectorstr selected_recno_data;
            for(int j = 0; j < fields.size(); j++){
                int index = field_order[fields[j]];
                // cout << "field order " << index << endl;
                selected_recno_data += all_recno_data[index];
                // cout << "the data being copied " << selected_recno_data[j] << endl;
            }
            s_table.insert_into(selected_recno_data);
            recnos.push_back(selected_recnos[i]);
        }
    }else{
        s_table.empty = true;
    }
    serial++;
    return s_table;
}

Table Table::select(const vectorstr &fields, vectorstr &str){
    Queue<Token*> in;
    for(int i = 0; i < str.size(); i++){
        // cout << "i " << str[i] << endl;
        if(str[i] == "and" || str[i] == "or"){
            // cout << "created and operator" << endl;
            Logical* l = new Logical(str[i]);
            in.push(l);
        }else if(str[i] == "<" || str[i] == ">" || str[i] == "<=" || str[i] == ">=" || str[i] == "="){
            // cout << "created relational operator" << endl;
            Relational* r = new Relational(str[i]);
            in.push(r);
        }else if(str[i] == "("){
            // cout << "created ( operator" << endl;
            in.push(new LeftParen());
        }else if(str[i] == ")"){
            // cout << "created ) operator" << endl;
            in.push(new RightParen());
        }else{
            // cout << "created a tokenstr obj" << endl;
            in.push(new TokenStr(str[i]));
        }
    }
    //shunting yard to post
    // cout << "infix queue" << endl;
    // in.print_pointers();
    // cout << endl << endl;
    ShuntingYard sy(in);
    Queue<Token*> post = sy.postfix();
    // cout << "result of shuntingyard postfix" << endl;
    // post.print_pointers();
    // cout << endl << endl;
    return select(fields,post);

    // return Table();
}

Table Table::select_all()
{
    fstream f;
    FileRecord r;
    string name = "_select_table_" + to_string(serial);
    //create a table
    Table t(name, table_fields);

    //open the binary file
    string bin_name = table_name + ".bin";
    open_fileRW(f, bin_name.c_str());
    int i = 0;
    vector<string> record;
    
    //fill in datas into r and get the bytes read
    long bytes = r.read(f, i);
    // after the very last file record, there will be noting to read.
    // so, bytes_read will become zero.
    while (bytes > 0){
        // record variable get only one FileRecord info including First, Last, Department.
        record = r.get_record();
        vector<string> content;
        // content variable get the values (field by field) of First, Last, Department.
        for (int j=0; j<table_fields.size(); j++){
            content += record[field_order[table_fields[j]]];
        }
        // insert content into the table
        t.insert_into(content);
        // put all the selected record numbers into indices.
        recnos.push_back(i);
        i++;
        // update bytes_read. bytes_read will be zero if reach the end.
        bytes = r.read(f, i);
    }
    f.close();
    serial++;
    return t;
}


vectorlong Table::select_recnos() {
    return recnos;
}

void Table::set_fields(vectorstr fieldnames){
    table_fields = fieldnames;
     for(int i = 0; i < fieldnames.size(); i++){
        _indicies.push_back(MMap<string,long>());
        field_order.insert(fieldnames[i],i);
    }
}

vectorstr Table::get_fields() {
    return table_fields;
}

void Table::reindex(vectorstr fields, long index) {
     for (int i = 0; i < fields.size(); i++){
        // cout << "index = " << index << endl;
        // cout<<"inserting: "<<fields[i]<<endl;
        // cout << "recno=" << index << endl;
        // cout << "size of indicies mm vec " << i << endl;
        _indicies[i].insert(fields[i], index);
        // cout << "_indicies[i] " << _indicies[i];
    }
}

ostream &operator<<(ostream &outs, Table print_me) {
    // TODO: insert return statement here
    if(!print_me.empty){
        outs << "Table Name: " << print_me.table_name << " , records: "
        << print_me.last_recno+1 << " serial: " << print_me.serial << endl << endl;
    }else{
        outs << "Table Name: " << print_me.table_name << " , records: 0 " << " serial: " << print_me.serial << endl << endl;
    }
    outs << setw(10) << "record";
    for(int i = 0; i < print_me.table_fields.size(); i++){
        outs << setw(25) << print_me.table_fields[i];
    }
    outs << endl << endl;

    FileRecord r;
    fstream f; 
    int i=0;

    open_fileRW(f, (print_me.table_name + ".bin").c_str());
    long bytes = r.read(f, i); 
    
    while (bytes>0){
        outs << "record " << i<<": "<< r << endl;
        i++;
        bytes = r.read(f, i); 
    }        
    
    return outs;
}
