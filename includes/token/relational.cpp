#include "relational.h"

Relational::Relational(){}

Relational::Relational(string tok):_op(tok){
    prec();
}

int Relational::prec(){
    _prec = 4; 
    return _prec;
}

ResultSet* Relational::evaluate(vector<MMap<string,long>>& table,map_sl fields,string f, string k){
    // cout << " we are in RELATIONAL operator evalute " << endl;
    vectorlong recnos;
    int field_index = fields[f];
    if(_op == "<"){
        // cout << " we are in < operator evalute " << endl;
        // cout << "field index = " << field_index << endl;
        mmap_sl::Iterator it = table[field_index].lower_bound(k);
        mmap_sl::Iterator begin = table[field_index].begin();
        // cout << "it before the loop " << *it << endl;
        // cout << "begin before loop " << *begin << endl;
        // cout << "table at that field" << table[field_index] << endl;
        while((*begin).key<(*it).key){
            // cout << " " <<  *begin << endl;
            int size = (*begin).value_list.size();
            for(int i = 0; i < size; i++){
                // cout << "size = " << size << endl;
                // cout << "inserting " << (*begin).value_list[i] << endl;
                recnos.push_back((*begin).value_list[i]);
            }
            begin++;
        }
    
    }else if(_op == ">"){
        // cout << " we are in > operator evalute " << endl;
        // cout << "field index = " << field_index << endl;
        // cout << "key " << k << endl;
        mmap_sl::Iterator it = table[field_index].upper_bound(k);
        mmap_sl::Iterator end = table[field_index].end();
        // cout << "it before the loop " << *it << endl;
        // cout << "table at that field" << table[field_index] << endl;
        while(it.exists()){
            // cout << "it = " << *it << endl;
            int size = (*it).value_list.size();

            for(int i = 0; i < size; i++){
                // cout << "size: " << size << endl;
                // cout << "inserting " << (*it).value_list[i];
                recnos.push_back((*it).value_list[i]);
            }
            it++;
        }
    }else if(_op == "<="){
        // cout << " we are in <= operator evalute " << endl;
        mmap_sl::Iterator it = table[field_index].lower_bound(k);
        mmap_sl::Iterator begin = table[field_index].begin();
        while((*begin).key <= (*it).key){
            int size = (*begin).value_list.size();
            // cout << "begin " << (*begin) << endl;
            // cout << "lower bound "
            for(int i = 0; i < size; i++){
                recnos.push_back((*begin).value_list[i]);
            }
            begin++;
        }
    }else if (_op == ">="){
        // cout << " we are in >= operator evalute " << endl;

        mmap_sl::Iterator it = table[field_index].lower_bound(k);
        mmap_sl::Iterator end = table[field_index].end();
        while(it.exists()){
            int size = (*it).value_list.size();
            for(int i = 0; i < size; i++){
                recnos.push_back((*it).value_list[i]);
            }
            it++;
        }
    }else if(_op == "="){
        // cout << "this is our field string" << f << endl;
        // cout << "index of our fiend for our table vector " << field_index << endl;
        recnos = table[field_index][k];
        //  cout << "table[index] " << table[field_index] <<endl;
        // for(int i = 0; i < recnos.size(); i++) {
        //     cout << "" << recnos[i] << " " ;
        // }
        // cout << endl;
    }else if(_op == "!="){

    }
    return new ResultSet(recnos);
}