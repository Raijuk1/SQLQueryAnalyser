#ifndef BPLUSTREE_H
#define BPLUSTREE_H
#include <cmath>
#include <iostream>
#include <iomanip>
#include <set>
#include <vector>
#include "btree_array_funcs.h"
using namespace std;

template <typename T>
class BPlusTree
{
public:
    class Iterator{
    public:
        friend class BPlusTree;
        Iterator(BPlusTree<T>* _it=NULL, int _key_ptr = 0):it(_it), key_ptr(_key_ptr){}

        T operator *(){
            return it->data[key_ptr];
        }

        Iterator operator++(int un_used){
            // cout << "post " << endl;
            // assert(it);
            Iterator hold = *this;
            key_ptr++;
            if(key_ptr == it->data_count){
                it = it->next;
                key_ptr = 0;
            }
            return hold;
        }
        Iterator operator++(){
            // cout << "pre " << endl;
            // assert(it);
            key_ptr++;
            
            if(key_ptr == it->data_count){
                it = it->next;
                key_ptr = 0;            
            }
            return *this;
        }
        bool exists(){
            return it != NULL;
        }
        friend bool operator ==(const Iterator& lhs, const Iterator& rhs){
            return (lhs.it == rhs.it && lhs.key_ptr == rhs.key_ptr);
        }
        friend bool operator !=(const Iterator& lhs, const Iterator& rhs){
            return (lhs.it != rhs.it && lhs.key_ptr != rhs.key_ptr);
        }
        void print_Iterator(){
            if (it){
                cout<<"iterator: ";
                print_array(it->data, it->data_count, key_ptr);
            }
            else{
                cout<<"iterator: NULL, key_ptr: "<<key_ptr<<endl;
            }
        }
        bool is_null(){return !it;}
        void info(){
            cout<<endl<<"Iterator info:"<<endl;
            cout<<"key_ptr: "<<key_ptr<<endl;
            cout<<"it: "<<*it<<endl;
        }

    private:
        BPlusTree<T>* it;
        int key_ptr;
    };

    BPlusTree(bool dups = false):child_count(0),data_count(0),dups_ok(dups),next(nullptr){}
    BPlusTree(T *a, int size, bool dups = false):data_count(0),child_count(0),dups_ok(dups),next(nullptr){
        for(int i = 0; i < size; i++){
            insert(a[i]);
        }
    }

    //big three:
    BPlusTree(const BPlusTree<T>& other){
        copy_tree(other);
    }
    ~BPlusTree(){
        clear_tree();
    }
    BPlusTree<T>& operator =(const BPlusTree<T>& RHS){
        if(this == &RHS){
            return *this;
        }
        clear_tree();

        copy_tree(RHS);

        return *this;
    }

    void copy_tree(const BPlusTree<T>& other){
        BPlusTree<T>* last = nullptr;
        copy_tree(other,last);
    }  //copy other into this object
    void copy_tree(const BPlusTree<T>& other, BPlusTree<T>*& last_node){
        // clear_tree();
        copy_array(data,other.data,data_count,other.data_count);
        child_count = other.child_count;
        dups_ok = other. dups_ok;
        // next = nullptr;
        for(int i = child_count-1; i >= 0; i--){
            subset[i] = new BPlusTree<T>;
            subset[i]->copy_tree(*other.subset[i]);
            if(other.subset[i]->is_leaf()){
                subset[i]->next = last_node;
                last_node = subset[i];
            }
            // if(last_node != nullptr){
            //     return;
            // }
        }
        // if(other.is_leaf()){
        //     if(!last_node){
        //         last_node = this;
        //         last_node->next = nullptr;
        //     }else{
        //         // this->next = 
        //     }
            // if(last_node == nullptr){
            //     // last_node = this;
            //     // last_node->next = nullptr;
            //     this->next = nullptr;
            //     last_node = this;
            // }else{
            //     this->next = last_node->next; // ?-?
            //     last_node->next = this; // :D
            // }
            /*
            
                [2]->|||
            
            */
        // }
        // else{
        //     // clear_tree();
        //     //data_count = other.data_count;
        //     // dups_ok = other.dups_ok;
        //     // copy_array(data,other.data,data_count,other.data_count);
            
        //     for(int i = 0; i < other.child_count; i++){
        //         subset[i] = new BPlusTree<T>(other.dups_ok);
        //         subset[i]->copy_tree(*other.subset[i]);
        //     } 
        //     child_count = other.child_count;
        // }
        
    }

    void insert(const T& entry){
        loose_insert(entry);
        // cout << "tree after loose_entry" << endl;
        // print_tree();
        // cout << endl; 
        if(data_count > MAXIMUM){
            BPlusTree<T>* temp_head = new BPlusTree<T>(dups_ok);
            copy_array(temp_head->data,data,temp_head->data_count,data_count);
            copy_array(temp_head->subset,subset,temp_head->child_count,child_count);
            // cout << "Printing Temp_head Tree" << endl;
            // temp_head->print_tree();
            // cout << endl;
            data_count = 0;
            child_count = 1;
            subset[0] = temp_head;
            fix_excess(0);
            //BTree
        }

    }   //insert entry into the tree
    void remove(const T& entry){
        loose_remove(entry);
        if(data_count==0 && child_count ==1){
            BPlusTree<T>* shrink_ptr = subset[0];
            copy_array(data,shrink_ptr->data,data_count,shrink_ptr->data_count);
            copy_array(subset,shrink_ptr->subset,child_count,shrink_ptr->child_count);
            delete shrink_ptr;
        }
    }   //remove entry from the tree
    void clear_tree(){
        // recursively delete all nodes in the tree
        for (int i = 0; i < child_count; i++) {
            subset[i]->clear_tree();
            delete subset[i];
            subset[i] = nullptr;
        }
        // delete all data elements in this node
        data_count = 0;
        // set child_count to 0 to mark this node as a leaf
        child_count = 0;    
        next = nullptr;
    }             //clear this object (delete all nodes etc.)

    bool contains(const T& entry) const{
        int i = first_ge(data,data_count,entry);
        bool found = i < data_count && data[i] == entry;
        if(is_leaf()){
            if(found){
                return true;
            }else{
                return false;
            }
        }else{
            if(found)
                return subset[i+1]->contains(entry);
            else
                return subset[i]->contains(entry);
        }
    } //true if entry can be found
    T& get(const T& entry){
        //If entry is not in the tree, add it to the tree
        //assert(contains(entry));

        if (!contains(entry))
            insert(entry);

        return get_existing(entry);
    }              //return a reference to entry
    const T& get(const T& entry)const{
        //If entry is not in the tree, add it to the tree
        //assert(contains(entry));

        if (!contains(entry))
            return NULL;
            //insert(entry);

        return get_existing(entry);
    }   //return a reference to entry

    T& get_existing(const T& entry){
        /*
        * ---------------------------------------------------------------
        * This routing explains plainly how the BPlusTree is organized.
        * i = first_ge
        *       |      found         |    !found         |
        * ------|--------------------|-------------------|
        * leaf  |  you're done       | it's not there    |
        *       |                    |                   |
        * ------|--------------------|-------------------|
        * !leaf | subset[i+1]->get() |  subset[i]->get() |
        *       | (inner node)       |                   |
        * ------|--------------------|-------------------|
        *       |                    |                   |
        *
        * ---------------------------------------------------------------
        *
        */
        //assert that entry is not in the tree.
        //assert(contains(entry));

        const bool debug = false;
        int i = first_ge(data, data_count, entry);
        bool found = (i<data_count && data[i]==entry);
        if (is_leaf()){
            if (found){
                return data[i];
            }else{
                if (debug) cout<<"get_existing was called with nonexistent entry"<<endl;
                //assert(found);
            }
        }else{
            if (found) //inner node
                return subset[i+1]->get_existing(entry);
                //or just return true?
            else //not found yet...
                return subset[i]->get_existing(entry);
        }
    }     //return a reference to entry

    Iterator find(const T& key){
        int i = first_ge(data,data_count,key);
        bool found = i < data_count && data[i] == key;
        if(is_leaf()){
            Iterator iter(this,i);
            if(found){
                return iter;
            }else{
                return Iterator(NULL);
            }
        }else{ 
            if(found){
                return subset[i+1]->find(key);
            }else{
                return subset[i]->find(key);
            }
        }  
    }         //return an iterator to this key.
                                         //     NULL if not there.
    Iterator lower_bound(const T& key){
       if(contains(key)){
            return find(key);
       }else{
            return upper_bound(key);
       }
    }  //return first that goes NOT BEFORE
                                         // key entry or next if does not
                                         // exist: >= entry
    Iterator upper_bound(const T& key){
        int i = first_ge(data, data_count, key);
        bool found = i < data_count && data[i] == key;
        if (is_leaf()){
            Iterator iter(this, i);
            // cout << "iter " << *iter << endl;
            if (found){
                // cout << "found: case " << endl;
                // ++iter;
                iter++;
                // cout << "iter after inc " << *iter <<endl;
               return iter;
            }
            else{
                if(i == data_count){
                    // cout << "i == datacount " ;
                    return Iterator(this->next,0);

                }else{
                    // cout << " NOT FOUND IN DC " << endl;
                    return iter;
                }
            }
        }
        else {
            if (found){
                // cout << " GO RIGHT " << endl;
                    return subset[i+1]->upper_bound(key);
            }
            else{
                // cout << " GO LEFT " << endl;
                    return subset[i]->upper_bound(key);
            }
        }



        // int i = first_ge(data,data_count,key);
        // bool found = (i < data_count && data[i] == key);
        // if (is_leaf()) {
        //     Iterator up(this, i);
        //     ++up;

        //     if (up.it) {
        //         return up;
        //     } else {
        //         return Iterator(NULL);
        //     }
        // } else if (found) {
        //     return subset[i + 1]->upper_bound(key);
        // } else {
        //     return subset[i]->upper_bound(key);
        // }
    }  //return first that goes AFTER key
                                         //exist or not, the next entry  >entry

    int size() const{
        if (is_leaf()) {
            return data_count;
        } else {
            int total = 0;
            for (int i = 0; i < child_count; i++) {
                total += subset[i]->size();
            }
            return total;
        }
    }                    //count the number of elements

    bool empty() const{return (data_count == 0);}                  //true if the tree is empty

    void print_tree(int level = 0, ostream &outs=cout) const{
         if(is_leaf()){
            cout << setw(level*2) << "^" << endl;
            for(int i = data_count-1; i >= 0; i--){
                outs << setw(level*2) << data[i] << endl;
            }
        }else{
            subset[child_count-1]->print_tree(level+4,outs);
            for(int i = data_count-1; i >= 0; i--){
                outs << setw(level*2) << data[i] << endl;
                subset[i]->print_tree(level+4,outs);
            }
        }
    }
    friend ostream& operator<<(ostream& outs, const BPlusTree<T>& print_me){
        print_me.print_tree(0, outs);
        return outs;
    }

    bool is_valid(){
         //should check that every data[i] < data[i+1]
        if (is_leaf())
            return true;
    
        //data[data_count-1] must be less than equal to 
        //  every subset[child_count-1]->data[ ]
        
        //every data[i] is greater than every subset[i]->data[ ]
        
        //B+Tree: Every data[i] is equal to subset[i+1]->smallest
        
        //Recursively validate every subset[i]
        T max_in_subset;
        bool first = true;
        for (int i = 0; i < child_count; i++) {
            if (!subset[i]->is_valid()) {
                return false;
            }
            if (first) {
                subset[i]->get_biggest(max_in_subset);
                first = false;
            } else {
                T temp;
                subset[i]->get_biggest(temp);
                if (temp < max_in_subset) {
                    return false;
                }
                max_in_subset = temp;
            }
        }
        return true;
    }
    string in_order(){
          string ss = "";

        if (!is_leaf()) {
            // Traverse first subset
            ss += subset[0]->in_order();

            // Traverse middle keys and their respective subsets
            for (int i = 0; i < data_count; i++) {
                ss += to_string(data[i]);
                ss += "|";
                ss += subset[i + 1]->in_order();
            }
        } else {
            // Traverse leaf nodes
            for (int i = 0; i < data_count; i++) {
                ss += to_string(data[i]);
                ss += "|";
            }
        }

        return ss;
    }

    string post_order(){
        string po = "";
        if (!is_leaf()) {
            
            po += subset[0]->post_order();
            
            for(int i = 0; i < data_count; i++){
                po += subset[i+1]->post_order();
                po += to_string(data[i]) += "|";
            }
        } else {
          for (int i = 0; i < data_count ; i++)
                po += to_string(data[i]) + "|";
        }
        return po;
    }   
    
    string pre_order(){
        string pre = "";
        if(!is_leaf()){

            for(int i = 0; i < data_count;i++){
                pre += to_string(data[i]) += "|";
                pre += subset[i]->pre_order();
            }
            pre += subset[data_count]->pre_order();

        }else{
            for(int i = 0; i < data_count;i++){
                pre += to_string(data[i]) + "|";
            }
        }
        return pre;
    }
    Iterator begin(){
        return Iterator(get_smallest_node());
    }
    Iterator end(){
        return Iterator(NULL);
    }
    ostream& list_keys(Iterator from = NULL, Iterator to = NULL){
        if (from == NULL) from = begin();
        if (to == NULL) to = end();
        for (Iterator it = from; it != to; it++)
            cout<<*it<<" ";
        return cout;

    }
    

    void make_tree(BPlusTree<T>& bt){
        bt.data[0] = 50;
        bt.data[1] = 100;
        bt.data_count = 2;
        bt.child_count = 3;
        bt.subset[0] = new BPlusTree<int>(dups_ok);
        bt.subset[0]->data[0] = 20;
        bt.subset[0]->data_count =1;
        bt.subset[0]->next = bt.subset[1];
        bt.subset[1] = new BPlusTree<int>(dups_ok);
        bt.subset[1]->data_count = 2;
        bt.subset[1]->data[0] = 50;
        bt.subset[1]->data[1] = 60;
        bt.subset[1]->next = bt.subset[2];
        bt.subset[2] = new BPlusTree<int>(dups_ok);
        bt.subset[2]->data_count = 2;
        bt.subset[2]->data[0] = 100;
        bt.subset[2]->data[1] = 200;
        bt.subset[2]->next = nullptr;
    }
private:
    static const int MINIMUM = 1;
    static const int MAXIMUM = 2 * MINIMUM;

    bool dups_ok;                        //true if duplicate keys are allowed
    int data_count;                      //number of data elements
    T data[MAXIMUM + 1];                 //holds the keys
    int child_count;                     //number of children
    BPlusTree* subset[MAXIMUM + 2];      //subtrees
    BPlusTree* next;
    bool is_leaf() const
    {return child_count==0;}             //true if this is a leaf node

    T* find_ptr(const T& entry){
            int i = first_ge(data, data_count, entry);
            bool found = (i<data_count && data[i] == entry);

            if (found && is_leaf()) {
                // Entry is found in this node and this is a leaf node
                return &data[i];
            } else if (!found && is_leaf()) {
                // Entry is not found in this node and this is a leaf node
                return nullptr;
            } else if (found && !is_leaf()) {
                // Entry is found in this node and this is an internal node
                return subset[i + 1]->find_ptr(entry);
            } else {
                // Entry is not found in this node and this is an internal node
                return subset[i]->find_ptr(entry);
            }
    }         //return a pointer to this key.
                                         // NULL if not there.

    //insert element functions
    void loose_insert(const T& entry){
        int i = first_ge(data,data_count,entry);
        bool found = (i < data_count && data[i] == entry);
        // bool found = (i < data_count && !(entry < data[i]));
        if(found){
            if(is_leaf()) {//if found and is_leaf deal w dups 
                if(dups_ok){
                    data[i] = data[i] + entry;
                }else{
                    data[i] = entry;
                }
            } else {//not leaf go to subset[i+1]
                subset[i+1]->loose_insert(entry);
                if (subset[i+1]->data_count > MAXIMUM) {
                    fix_excess(i+1);
                }
            }
        }else{
            if(is_leaf()){//leaf and not found just insert
                // cout << i << endl;
                insert_item(data,i,data_count,entry);
            }else{//neither keep traversing 
                subset[i]->loose_insert(entry);
                if(subset[i]->data_count > MAXIMUM){
                    fix_excess(i);
                }
            }
        }
    }   //allows MAXIMUM+1 data elements in
                                         //   the root
    void fix_excess(int i){
        //Add a new subset at location i+1 of this node
        insert_item(subset,i+1,child_count,new BPlusTree<T>(dups_ok));


        // split subset[i] (both the subset array and the data array) and move half into subset[i+1]
        BPlusTree<T>* new_sub = subset[i+1];
        BPlusTree<T>* current_subset = subset[i];

        split(subset[i]->data,subset[i]->data_count,subset[i+1]->data,subset[i+1]->data_count);// 
        split(subset[i]->subset,subset[i]->child_count,subset[i+1]->subset,subset[i+1]->child_count);//       

        //detach the last data item of subset[i] and bring it and insert it into this node's data[]
        T mid;
        detach_item(subset[i]->data,subset[i]->data_count,mid);
        insert_item(data, i, data_count, mid);
        //BTREE fix_excess
        if(current_subset->is_leaf()){
            //delete_item(current_subset->data,current_subset->data_count-1,current_subset->data_count,mid);
            insert_item(new_sub->data,0,new_sub->data_count,mid);
            subset[i+1]->next = subset[i]->next;
            subset[i]->next = subset[i+1];
        }
        



        // }else{
        //     for(int j = 0; j < MINIMUM + 1; j++)
        //         new_sub->subset[j] = current_subset->subset[j+MINIMUM+1];

        //     new_sub->child_count = MINIMUM+1;
        //     current_subset->child_count = MINIMUM+1;
        //     // split(current_subset->subset,current_subset->child_count,new_sub->subset,new_sub->child_count);//       
        // }
        
    }                                           //fix excess of data elements
                                                //                  in child i

    //remove element functions:
    void loose_remove(const T& entry){
        int i = first_ge(data,data_count,entry);
        bool found = (i < data_count && data[i] == entry);
        if(is_leaf()){
            if(found){
                T garb;
                delete_item(data,i,data_count,garb);
            }
        }else if(found){
            subset[i+1]->loose_remove(entry);
            if(subset[i+1]->data_count < MINIMUM){
                fix_shortage(i+1);

            //     //check if entry is still in data
            //     bool in_this_node = false;
            //     int index;
            //     for(int k = 0; k < data_count; k++){
            //         if(data[k] == entry){
            //             in_this_node = true;
            //             index = k;
            //         }  
            //     }
            //     if(in_this_node){
            //         subset[i+1]->get_smallest(data[index]);
            //     }else{
            //         T* replace = &get_existing(entry);
            //         //check subset[i+1] if not 
            //         subset[i+1]->get_smallest(*replace);
            //     }
            // }else{
            }
            BPlusTree<T>* smallest = subset[i+1]->get_smallest_node();
            data[i] = smallest->data[0];
                //data[i] = entry;
            
        }else{
            subset[i]->loose_remove(entry);
            if(subset[i]->data_count < MINIMUM){
                fix_shortage(i);
            }
        }
    }  //allows MINIMUM-1 data elements
                                        //  in the root

    BPlusTree<T>* fix_shortage(int i){
        if(i>0 && subset[i-1]->data_count > MINIMUM){//if right sibling has extra data items
            transfer_right(i);
        }else if(i<child_count-1 && subset[i+1]->data_count > MINIMUM){//if left sibling has extra data items
            transfer_left(i);
        }else if(i>0 && subset[i-1]->data_count == MINIMUM){//if there is only left sibiling
            merge_with_next_subset(i-1);
        }else if(i < child_count - 1 && subset[i+1]->data_count == MINIMUM){//
            merge_with_next_subset(i);
        }
        return subset[i];
    }  //fix shortage in child i
    // and return the smallest key in this subtree
    BPlusTree<T>* get_smallest_node(){
        if(is_leaf()){
            return this;
        }else{
            return subset[0]->get_smallest_node();
        }
    }
    void get_smallest(T& entry){
        BPlusTree<T>* smallest_node = get_smallest_node();
        entry = smallest_node->data[0];
    }      //entry := leftmost leaf

    void get_biggest(T& entry){
        if(is_leaf()){
            entry = data[data_count-1];
        }else{
            subset[child_count-1]->get_biggest(entry);
        }
    }       //entry := rightmost leaf

    void remove_biggest(T& entry){
        if(is_leaf()){
            detach_item(data,data_count,entry);
        }else{
            subset[child_count-1]->remove_biggest(entry);
            if(subset[child_count-1]->data_count < MINIMUM){
                fix_shortage(child_count-1);
            }
        }
    }    //remove the biggest child of tree->entry

    void transfer_left(int i){
        T entry;
        BPlusTree<T>* dest = subset[i];
        BPlusTree<T>* right = subset[i+1];
        if(subset[i]->is_leaf()){
            delete_item(right->data,0,right->data_count,entry);
            attach_item(dest->data,dest->data_count,entry);
            insert_item(data,i,data_count,right->data[0]);
        }else{
            T from_parent;
            delete_item(data,i,data_count,from_parent);            
            attach_item(dest->data,dest->data_count,from_parent);

            T to_parent;
            delete_item(right->data,0,right->data_count,to_parent);
            insert_item(data,i,data_count,to_parent);//

            if(!right->is_leaf()){
                BPlusTree<T>* entyr_sub;
                delete_item(right->subset,0,right->child_count,entyr_sub);
                attach_item(dest->subset,dest->child_count,entyr_sub);
            }
        }

    }        //transfer one element LEFT from child i

    void transfer_right(int i){
        BPlusTree<T>* dest = subset[i];
        BPlusTree<T>* left = subset[i-1];
        T entry;
        if(subset[i]->is_leaf()){
            detach_item(left->data,left->data_count,entry);
            insert_item(dest->data,0,dest->data_count,entry);
            data[i] = entry;
        }else{
            delete_item(data,i,data_count,entry);
            insert_item(dest->data,0,dest->data_count,entry);

            detach_item(left->data,left->data_count,entry);
            insert_item(data,i,data_count,entry);
            
            if(!subset[i]->is_leaf()){
                BPlusTree<T>* entry_sub;
                detach_item(left->subset,left->child_count,entry_sub);
                insert_item(dest->subset,0,dest->child_count,entry_sub);
            }
        }
    }       //transfer one element RIGHT from child i

    BPlusTree<T> *merge_with_next_subset(int i){
        BPlusTree<T>* left = subset[i];
        BPlusTree<T>* right = subset[i+1];
        T entry = data[i];
        if(subset[i]->is_leaf()){
            delete_item(data,i,data_count,entry);
            merge(left,left->data_count,right,right->data_count);
            left->next = right->next;            
            delete right;
            delete_item(subset,i+1,child_count,right);
        }else{
            delete_item(data,i,data_count,entry);
            attach_item(left->data,left->data_count,entry);

            merge(left,left->data_count,right,right->data_count);
            merge(left->subset,left->child_count,right->subset,right->child_count);
            
            delete right;
            BPlusTree<T>* trash;
            delete_item(subset,i+1,child_count,trash);
        }
        return subset[i];
    } //merge subset i with  i+1

};

#endif /* BPLUSTREE_H */
