#ifndef BTREE_ARRAY_FUNCTIONS_H
#define BTREE_ARRAY_FUNCTIONS_H
#include <cmath>
#include <iostream>
#include <iomanip>
#include <set>
#include <vector>

using namespace std;

template <class T>
T maximal(const T& a, const T& b);                      //return the larger of the two items

template <class T>
void swap(T& a, T& b);  //swap the two items

template <class T>
int index_of_maximal(T data[ ], int n);                 //return index of the largest item in data

template <class T>
void ordered_insert(T data[ ], int& n, T entry);        //insert entry into the sorted array
                                                        //data with length n

template <class T>
int first_ge(const T data[ ], int n, const T& entry);   //return the first element in data that is
                                                        //not less than entry

template <class T>
void attach_item(T data[ ], int& n, const T& entry);    //append entry to the right of data

template <class T>
void insert_item(T data[ ], int i, int& n, T entry);    //insert entry at index i in data

template <class T>
void detach_item(T data[ ], int& n, T& entry);          //remove the last element in data and place
                                                        //it in entry

template <class T>
void delete_item(T data[ ], int i, int& n, T& entry);   //delete item at index i and place it in entry

template <class T>
void merge(T data1[ ], int& n1, T data2[ ], int& n2);   //append data2 to the right of data1

template <class T>
void split(T data1[ ], int& n1, T data2[ ], int& n2);   //move n/2 elements from the right of data1
                                                        //and move to data2

template <class T>
void copy_array(T dest[], const T src[],
                int& dest_size, int src_size);              //copy src[] into dest[]

template <class T>
void print_array(const T data[], int n, int pos = -1);  //print array data

template <class T>
bool is_gt(const T data[], int n, const T& item);       //item > all data[i]

template <class T>
bool is_le(const T data[], int n, const T& item);       //item <= all data[i]

//-------------- Vector Extra operators: ---------------------

template <typename T>
ostream& operator <<(ostream& outs, const vector<T>& list); //print vector list

template <typename T>
vector<T>& operator +=(vector<T>& list, const T& addme); //list.push_back addme


//=========================================================
//-------------------FUNCTION DEFINITIONS------------------
//=========================================================

template <class T>
T maximal(const T& a, const T& b){
    return max(a,b);
}                      //return the larger of the two items

template <class T>
void swap(T& a, T& b){
    T temp = a;
    a = b;
    b = temp;
}  //swap the two items

template <class T>
int index_of_maximal(T data[ ], int n){
    int max = 0;
    for(int i = 1; i < n; i++){
        if(data[i] > data[max]){
            max = i;
        }
    }
    return max;
}                 //return index of the largest item in data

template <class T>
void ordered_insert(T data[ ], int& n, T entry){
    if(n<=0){
        data[n] = entry;
        n++;
        return;
    }
    for(int i = n; i > 0; i--){
        if(data[i-1] <  entry){
            data[i] = entry;
            n++;
            break;
        }else{
            data[i] = data[i-1];
        }
    }     
}                                                       //insert entry into the sorted array
                                                        //data with length n

template <class T>
int first_ge(const T data[ ], int n, const T& entry){
    int i = 0;
    while (i < n && data[i] < entry){
        i++;
    }
    return i;
    // for(int i = 0; i < n; i++){
    //     if(data[i] >= entry){
    //         return i;
    //     }
    // }
    return n;
}   //return the first element in data that is
                                                        //not less than entry

template <class T>
void attach_item(T data[ ], int& n, const T& entry){
    data[n] = entry;
    n++;
}    //append entry to the right of data

template <class T>
void insert_item(T data[ ], int i, int& n, T entry){
    data[n++] = T();
    for(int j = n-1; j > i; j--){
        data[j] = data[j-1];
    }
    data[i] = entry;
    // n++;
}    //insert entry at index i in data

template <class T>
void detach_item(T data[ ], int& n, T& entry){
    entry = data[n-1];
    n--;
}          //remove the last element in data and place
                                                        //it in entry

template <class T>
void delete_item(T data[ ], int i, int& n, T& entry){
    entry = data[i];
    for(int j = i + 1; j < n; j++){
        data[j-1] = data[j];
    }
    n--;
}   //delete item at index i and place it in entry

template <class T>
void merge(T data1[ ], int& n1, T data2[ ], int& n2){
    for(int i = 0; i < n2; i++){
        data1[n1+i] = data2[i];
    }
    n1 += n2;
    n2 = 0;
}   //append data2 to the right of data1

template <class T>
void split(T data1[ ], int& n1, T data2[ ], int& n2){
    int split = n1/2;
    if(n1%2 != 0){
        n2 = split;
        n1 = split+1;
        for(int i = 0; i < split; i++){
            data2[i] = data1[(split+1+i)];
        }
    }
    else{
        n2 = split;
        n1 = split;
        for(int i = 0; i <= split; i++){
            data2[i] = data1[(split+i)];
        }
    }
}   //move n/2 elements from the right of data1
                                                        //and move to data2

template <class T>
void copy_array(T dest[], const T src[], int& dest_size, int src_size){
    dest_size = src_size;
    for(int i = 0 ; i < src_size; i++){
        dest[i] = src[i];
    }
}              //copy src[] into dest[]

template <class T>
void print_array(const T data[], int n, int pos){
    if(pos >= 0){
        cout << "data[" << data[pos] << "]"<< endl;
        return;
    }
    for(int i = 0; i < n; i++){
        cout << "[" << data[i] << "] "; 
    }
    cout << endl;
}  //print array data

template <class T>
bool is_gt(const T data[], int n, const T& item){
    bool gt = true;
    for(int i = 0; i < n; i++){
        if(item <= data[i]){
            return false;
        }
    }
    return true;
}       //item > all data[i]

template <class T>
bool is_le(const T data[], int n, const T& item){
    for(int i = 0; i < n; i++){
        if(item > data[i]){
            return false;
        }
    }
    return true;
}       //item <= all data[i]

//-------------- Vector Extra operators: ---------------------

template <typename T>
ostream& operator <<(ostream& outs, const vector<T>& list){
    int size = list.size();
    // outs << "<";
    for(int i = 0; i < size; i++){
        outs << list[i] << " ";
    }
    // outs << ">";
    return outs;
} //print vector list

template <typename T>
vector<T>& operator +=(vector<T>& list, const T& addme){
    list.push_back(addme);
    return list;
} //list.push_back addme


#endif /* BTREE_ARRAY_FUNCTIONS_H */
