#ifndef FILE_RECORD_H
#define FILE_RECORD_H
#include <iostream>
#include <iomanip>
#include <string.h>
#include "utilities.h"
#include <vector>
#include <string>
using namespace std;

class FileRecord{
public:
    //when you construct a FileRecord, it's either empty or it
    //  contains a word
    FileRecord(){
        for(int i = 0; i<MAX; i++)
            _record[i][0] = '\0';

        recnum = -1;
        //['\0'|  | G | a | r | b | a   |  g  |  e |    ]
    }

    FileRecord(char str[]):FileRecord(){
        for(int i=0; i < MAX; i++)
            strncpy(_record[i], str, MAX);
    }
    
    FileRecord(string s):FileRecord(){
        for(int i = 0; i < MAX; i++){
            recnum++;
            strncpy(_record[i], s.c_str(), MAX);
        }
    }
    FileRecord(vector<string> vc):FileRecord(){
        // strncpy(_record,vc[0].c_str(),MAX);
        // for(int i = 1; i < vc.size(); i++){
        //     strcat(_record,vc[i].c_str());
        // }
        recnum = 0;
        for(int i = 0; i < vc.size(); i++){
            recnum++;
            strncpy(_record[i],vc[i].c_str(),MAX+1);
        }
        _record[vc.size()][0] = '\0';
    }

    long write(fstream& outs);              //returns the record number
    long read(fstream& ins, long recno);    //returns the number of bytes
                                            //      read = MAX, or zero if
                                            //      read passed the end of file
    vector<string> get_record();            //returns a vector of strings from data in record

    friend ostream& operator<<(ostream& outs, const FileRecord& r);

    

// private:
    static const int MAX = 100;
    
    int recnum;
    // int size;/

    vector<string> data;
    // void init_record();
    char _record[MAX][MAX+1]; //NULL char
};

#endif /* FILE_RECORD_H */
