#ifndef MULTIMAP_H
#define MULTIMAP_H
#include <cmath>
#include <iostream>
#include <iomanip>
#include <set>
#include <vector>
#include "bplustree.h"
// #include "../parser/parser.h"
using namespace std;


template <typename K, typename V>
struct MPair{
    K key;
    vector<V> value_list;

    //--------------------------------------------------------------------------------
    /*      MPair CTORs:
     *  must have these CTORs:
     *  - default CTOR / CTOR with a key and no value: this will create an empty vector
     *  - CTOR with a key AND a value: pushes the value into the value_list
     *  _ CTOR with a key and a vector of values (to replace value_list)
     */
    //--------------------------------------------------------------------------------
    MPair(const K& k=K()):key(k){

    }
    MPair(const K& k, const V& v){
        key = k;
        value_list.push_back(v);
    }
    MPair(const K& k, const vector<V>& vlist):key(k),value_list(vlist){
    }
    //--------------------------------------------------------------------------------

    //You'll need to overlod << for your vector:
    friend ostream& operator <<(ostream& outs, const MPair<K, V>& print_me){
        outs<<print_me.key<<" : "<<print_me.value_list<<" ";
        return outs;
    }
   friend bool operator ==(const MPair<K, V>& lhs, const MPair<K, V>& rhs){
        return (lhs.key == rhs.key);
    }
    friend bool operator < (const MPair<K, V>& lhs, const MPair<K, V>& rhs){
        return (lhs.key < rhs.key);
    }
    friend bool operator <= (const MPair<K, V>& lhs, const MPair<K, V>& rhs){
        return (lhs.key <= rhs.key);
    }
    friend bool operator > (const MPair<K, V>& lhs, const MPair<K, V>& rhs){
        return (lhs.key > rhs.key);
    }
    friend bool operator >= (const MPair<K, V>&lhs, const MPair<K, V>& rhs){
        return lhs.key >= rhs.key;
    }
    friend MPair<K, V> operator + (const MPair<K, V>& lhs, const MPair<K, V>& rhs){
        MPair<K, V> result(lhs.key, lhs.value_list);

        for (int i = 0; i < rhs.value_list.size(); ++i)
            result.value_list += (rhs.value_list[i]);

        return result;
    }
};

template <typename K, typename V>
class MMap
{
public:
    typedef BPlusTree<MPair<K, V> > map_base;
    class Iterator{
    public:
        friend class MMap;
        Iterator():_it(NULL){}
        Iterator(typename map_base::Iterator it):_it(it){

        }
        Iterator operator ++(int unused){
            Iterator hold = *this;
            _it++;
            return *this;
        }
        Iterator operator ++(){
            ++_it;
            return *this;
        }
        bool exists(){
            return _it.exists();
        }
        MPair<K, V> operator *(){
            return *_it;
        }
        friend bool operator ==(const Iterator& lhs, const Iterator& rhs){
            return (lhs._it == rhs._it);
        }
        friend bool operator !=(const Iterator& lhs, const Iterator& rhs){
            return (lhs._it != rhs._it);
        }

    private:
        typename map_base::Iterator _it;
    };

    MMap(){
        mmap = BPlusTree<MPair<K, V> >(true);
    }

//  Iterators
    Iterator begin(){
       return (mmap.begin());
    }
    Iterator end(){
        return (mmap.end());
    }

//  Capacity
    int size() const{
        return mmap.size();
    }
    bool empty() const{
        return mmap.empty();
    }

//  Element Access
    const vector<V>& operator[](const K& key) const{
        return mmap.get(key).value_list;
    }
    vector<V>& operator[](const K& key){
        //return mmap.get(MPair(key)).value_list;
        // K key_dup = mmap.get(key);
        // return mmap[key_dup];
        MPair<K, V> mpair_entry(key);
        return mmap.get(key).value_list;
    }

    vector<V>& at(const K& key){
        MPair<K, V> mpair_entry(key);
        return mmap.get(key).value_list;
    }

    const vector<V>& at(const K& key) const{
        return mmap.get(key).value_list;
    }


//  Modifiers
    void insert(const K& k, const V& v){
        mmap.insert(MPair<K,V>(k,v));
    }
    void erase(const K& key){
        mmap.remove(key);
    }
    void clear(){
        mmap.clear_tree();
    }   

//  Operations:
    bool contains(const K& key) const{
        return mmap.contains(key);
    }
    vector<V> &get(const K& key){
        return mmap.get(MPair<K,V>(key)).value_list;
    }

    Iterator find(const K& key){
        return mmap.find(key);
    }
    int count(const K& key){
        return mmap[key].size();
    }

    Iterator lower_bound(const K& key){
        return mmap.lower_bound(key);
    }
    
    Iterator upper_bound(const K& key){
        return mmap.upper_bound(key);
    }

    // Iterator equal_range(const K& key){

    // }
    // I have not writtent hese yet, but we will need them:
    //    int count(const K& key);
    //    lower_bound
    //    upper_bound
    //    equal_range:



    bool is_valid(){
        return mmap.is_valid();
    }

    friend ostream& operator<<(ostream& outs, const MMap<K, V>& print_me){
        outs<<print_me.mmap<<endl;
        return outs;
    }
    
    void print_lookup(){ 
        // cout << "we are in print look up " << endl;
        MMap<K,V>::Iterator it = mmap.begin();
        // cout << "it before loop " << *it << endl; 
        while(it.exists()){
            cout << *it << endl;
            it++;
        }
    }
private:
    BPlusTree<MPair<K, V> > mmap;
};

#endif /* MULTIMAP_H */
