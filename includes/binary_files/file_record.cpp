#include "file_record.h"

long FileRecord::write(fstream& outs){
    outs.seekg(0, outs.end);
    long pos = outs.tellp();    //retrieves the current position of the
    //                             //      file pointer
    // outs.seekp(0,ios_base::end);
    //pay attention to this:
    // outs.write(&record[0], sizeof(record));
    // for(int i = 0; i < MAX; i++)
     outs.write(_record[0], sizeof(_record));

    // return outs.tellg()/sizeof(_record); 
    return pos/sizeof(_record);  //record numbers
}              //returns the record number

long FileRecord::read(fstream& ins, long recno){
     //returns the number of bytes read.
    //    r.read(f, 6);
    //    cout<<r<<endl;
    long pos= recno * sizeof(_record);
    ins.seekg(pos, ios_base::beg);

    ins.read(&_record[0][0], sizeof(_record));
    // ins.read(_record[0], sizeof(_record));
    recnum = 0;
    for(int i = 0; _record[i][0] != '\0'; i++){
        recnum++;
    }
    //don't you want to mark the end of  the cstring with null?
    //_record[] => [zero'\0'trash trash trash trash]
    //don't need the null character, but for those of us with OCD and PTSD:
    _record[0][ins.gcount()] = '\0';
    return ins.gcount();
}    //returns the number of bytes
                                            //      read = MAX, or zero if
                                            //      read passed the end of file


ostream& operator<<(ostream& outs, const FileRecord& r){
    for(int i = 0; i < r.recnum;i++){
        // if(r._record[i][0] == '\0')
        //     break;

        outs << setw(25) << r._record[i];
    }
    return outs;
}


vector<string> FileRecord::get_record(){
    if(!data.empty())
        data.clear();
        
    for(int i = 0; i < recnum; i++){
        // cout << "_record[] at " << i << " " << _record[i] << endl;
        data.push_back(_record[i]);
    }
    return data;
}




// vector<string> FileRecord::get_record(){}