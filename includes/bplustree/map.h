#ifndef MAP_H
#define MAP_H
#include <cmath>
#include <iostream>
#include <iomanip>
#include <set>
#include <vector>

using namespace std;
#include "bplustree.h"
template <typename K, typename V>
struct Pair{
    K key;
    V value;

    Pair(const K& k=K(), const V& v=V()):key(k),value(v){

    }
    friend ostream& operator <<(ostream& outs, const Pair<K, V>& print_me){
        outs << "Key: " << print_me.key << "Value: " << print_me.value << endl;
    }
    friend bool operator ==(const Pair<K, V>& lhs, const Pair<K, V>& rhs){
        return lhs.key == rhs.key;
    }
    friend bool operator < (const Pair<K, V>& lhs, const Pair<K, V>& rhs){
        return lhs.key < rhs.key;
    }
    friend bool operator > (const Pair<K, V>& lhs, const Pair<K, V>& rhs){
        return lhs.key > rhs.key;
    }  
    friend bool operator <= (const Pair<K, V>& lhs, const Pair<K, V>& rhs){
        return (lhs.key <= rhs.key);
    }
    friend bool operator >=(const Pair<K,V>& lhs, const Pair<K,V>& rhs){
        return (lhs.key >= rhs.key);
    }
    friend Pair<K, V> operator + (const Pair<K, V>& lhs, const Pair<K, V>& rhs){
        return rhs;
    }
};
template <typename K, typename V>
class Map
{
public:
    typedef BPlusTree<Pair<K, V> > map_base;
    class Iterator{
    public:
        friend class Map;
        Iterator():_it(NULL){}
        Iterator(typename map_base::Iterator it):_it(it){

        }
        Iterator operator ++(int unused){
            return ++_it;
        }
        Iterator operator ++(){
            return _it++;
        }
        Pair<K, V> operator *(){
            return *_it;
        }
        friend bool operator ==(const Iterator& lhs, const Iterator& rhs){
            return lhs._it == rhs._it;
        }
        friend bool operator !=(const Iterator& lhs, const Iterator& rhs){
            return lhs._it != rhs._it;
        }
    private:
        typename map_base::Iterator _it;

    };

    Map():key_count(0){

    }
//  Iterators
    Iterator begin(){
        return Iterator(map.begin());
    }
    Iterator end(){
        return Iterator(map.end());
    }

//  Capacity
    int size() const{
        return map.size();
    }
    bool empty() const{
        return map.empty();
    }

//  Element Access
    V& operator[](const K& key){
        Pair<K, V> pair_entry(key);
        return map.get(pair_entry).value;
    }
    V& at(const K& key){
        Pair<K, V> pair_entry(key);
        return map.get(pair_entry).value;
    }
    const V& at(const K& key) const{
       return map[key];
    }


//  Modifiers
    void insert(const K& k, const V& v){
        Pair<K,V> temp(k,v);
        if(!map.contains(temp))
            map.insert(temp);
        else{
            temp.value = v;
        }
    }
    void erase(const K& key){
        Pair<K, V> temp(key);
        // if (map.contains(temp)) {
        //     map.remove(temp);
        //     key_count--;
        // }
    }
    void clear(){

    }
    
    V get(const K& key){
        Pair<K,V>temp(key);
        Iterator it = map.find(temp);
        if(map.contains(key)){
            Pair<K,V> found = *it;
            return found.value;
        }else{
            insert(key,V());
            return V();
        }
    }

//  Operations:
    Iterator find(const K& key){
        return Iterator(map.find(key));
    }
    bool contains(const Pair<K, V>& target) const{
        return map.contains(target.key);
    }

    int count(const K& key){
        return map.size();
    }

    Iterator lower_bound(const K& key){
        return Iterator(map.lower_bound(key));
    }

    Iterator upper_bound(const K& key){
        return Iterator(map.upper_bound(key));
    }
    

    bool is_valid(){return map.is_valid();}

    friend ostream& operator<<(ostream& outs, const Map<K, V>& print_me){
        outs<<print_me.map<<endl;
        return outs;
    }
private:
    int key_count;
    BPlusTree<Pair<K, V> > map;
};

#endif /* MAP_H */
