#include "logical.h"

Logical::Logical():Operator(){

}
Logical::Logical(string tok):Operator(){
    _op = tok;
    prec();
}

int Logical::prec(){
    if(_op == "or"){
        _prec = 1;
    }else if(_op == "and"){
        _prec = 2;
    }else if(_op == "not"){
        _prec = 3;
    }
    return _prec;
}

ResultSet* Logical::evaluate(vector<MMap<string,long>>& table, map_sl fields,vectorlong f, vectorlong k){
    // cout << " we are in LOGICAL EVAL" << endl; 
    vectorlong recnos;
    sort(f.begin(),f.end());
    sort(k.begin(),k.end());
    if(_op == "and"){
        set_intersection(f.begin(),f.end(),k.begin(),k.end(),back_inserter(recnos));
        // int size = recnos.size();
        // cout << " printing recnos to see if it works ANNDANDAND" << endl;
        // for(int i = 0; i < size; i++){
        //     cout << recnos[i] << " " ;
        // }
        // cout << endl;
    }else if(_op == "or"){
       set_union(f.begin(),f.end(),k.begin(),k.end(),back_inserter(recnos));
    //    int size = recnos.size();
        // cout << " printing recnos to see if it works OROROROROR" << endl;
        // for(int i = 0; i < size; i++){
        //     cout << recnos[i] << " " ;
        // }
        // cout << endl;
    }
    // cout << "this is our field string" << f << endl;
    // int index = fields[f];
    // cout << "index of our field for table vector " << index << endl;
    // recnos = table[index][k];

    // cout << "table[index] " << table[index] <<endl;
    // for(int i = 0; i < recnos.size(); i++) {
    //     cout << "" << recnos[i] << " " ;
    // }
    // cout << endl;
    return new ResultSet(recnos);
}