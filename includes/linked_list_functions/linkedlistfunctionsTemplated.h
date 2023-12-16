#ifndef LINKEDLISTFUNCTIONSTEMPLATED_H
#define LINKEDLISTFUNCTIONSTEMPLATED_H
#include <iostream>
using namespace std;
#include "../node/node.h"
#include <cassert>
//Linked List General Functions:
template <typename T>
void _print_list(node<T>* head);
//recursive fun! :)
template <typename T>
void _print_list_backwards(node<T> *head);

//return ptr to key or NULL
template <typename T>
node<T>* _search_list(node<T>* head, T key);


template <typename T>
node<T>* _insert_head(node<T> *&head, T insert_this);

//insert after ptr: insert head if marker null
template <typename T>
node<T>* _insert_after(node<T>*& head, node<T> *after_this, T insert_this);

//insert before ptr: insert head if marker null
template <typename T>
node<T>* _insert_before(node<T>*& head, node<T>* before_this, T insert_this);

//ptr to previous node
template <typename T>
node<T>* _previous_node(node<T>* prev_to_this);

//delete, return item
template <typename T>
T _delete_node(node<T>*& head, node<T>* delete_this);

//duplicate the list...
template <typename T>
node<T>* _copy_list(node<T>* head);

//duplicate the list, return pointer to last node in dest... 
//     use this function in your queue big three 
template <typename T>
node<T> *_copy_list(node<T> *&dest, node<T> *src);

//delete all the nodes
template <typename T>
void _clear_list(node<T>*& head);

//_item at this position
template <typename T>
T& _at(node<T>* head, int pos);

//=======================================================
//--------------------DEFINITIONS------------------------
//=======================================================

template <typename T>
void _print_list(node<T>* head){
    node<T>* walker = head;
    while(walker != nullptr){
        cout << *walker;
        walker = walker->_next;
    }
    cout << "|||" << endl;
}

//recursive fun! :)
template <typename T>
void _print_list_backwards(node<T> *head){

}

//return ptr to key or NULL
template <typename T>
node<T>* _search_list(node<T>* head, T key){
    // assert(head && "_search_list:: You cannot search an empty list");
    node<T>* walker = head;
    while(walker != nullptr){
        if(walker->_item == key){
            return walker;
        }
        walker = walker->_next;
    }
    return nullptr;
}


template <typename T>
node<T>* _insert_head(node<T> *&head, T insert_this){
    node<T>* new_node = new node<T>(insert_this,head,nullptr);
    if(head != nullptr){
        node<T>* new_node = new node<T>(insert_this);
        new_node->_next = head;
        head->_prev = new_node;
        head = new_node;
    }else{
        head = new node<T>(insert_this);
    }
    return head;
}

/*
[]<->|||



*/


//insert after ptr: insert head if marker null
template <typename T>
node<T>* _insert_after(node<T>*& head, node<T> *after_this, T insert_this){
    if(after_this == nullptr || head == nullptr){
        head = _insert_head(head,insert_this);
        return head;
    }else{
        // node<T>* _next_holder = after_this->_next;
        node<T>* new_node = new node<T>(insert_this,after_this->_next,after_this);
        // if(_next_holder != nullptr){
        //     _next_holder->_prev = new_node;
        // }
        after_this->_next = new_node;
        return new_node;
    }
}

//insert before ptr: insert head if marker null
template <typename T>
node<T>* _insert_before(node<T>*& head, node<T>* before_this, T insert_this){
    if(before_this == nullptr){
        head = _insert_head(head,insert_this);
        return head;
    }
    node<T>* _prev_holder = before_this->_prev;
    node<T>* new_node = new node<T>(insert_this,before_this,before_this->_prev);
    if(_prev_holder != nullptr){
        _prev_holder->_next = new_node;
    }
    before_this->_prev = new_node;
    return new_node;
}

//ptr to previous node
template <typename T>
node<T>* _previous_node(node<T>* prev_to_this){
    return prev_to_this->_prev;
}

//delete, return item
template <typename T>
T _delete_node(node<T>*& head, node<T>* delete_this){
    assert(head != nullptr && "you can't delete nothing");
    if(!head)
        return NULL;
        
    T item = delete_this->_item;
    node<T>* next_holder = delete_this->_next;             // holds the next of delete_tihs
    node<T>* prev_holder = delete_this->_prev; 
    if(delete_this == head){
        if(next_holder != nullptr){
            next_holder->_prev = nullptr;
        }
        head = next_holder;                                // reassign the head                                                 // holds the next of head
        delete delete_this;                                        
    }else{
        if(next_holder != nullptr){
            next_holder->_prev = prev_holder;
        }
            prev_holder->_next = next_holder;
        delete delete_this;
       
    }
    return item;
}

//duplicate the list...
template <typename T>
node<T>* _copy_list(node<T>* head){
    if(head == nullptr)
        return nullptr;
    node<T>* copy_head = nullptr;
    node<T>* main_walker = head;
    node<T>* copy_walker = copy_head;
    while(main_walker != nullptr){
        copy_walker = _insert_after(copy_head, copy_walker, main_walker->_item);
        main_walker = main_walker->_next;
    }
    return copy_head;
}

//duplicate the list, return pointer to last node in dest... 
//     use this function in your queue big three 
template <typename T>
node<T> *_copy_list(node<T> *&dest, node<T> *src){
    dest = nullptr;
    dest = _copy_list(src);
    node<T>* walker = dest;
    if(dest){
        while(walker->_next != nullptr){
            walker = walker->_next;
        }
    }
    return walker;
}

//delete all the nodes
template <typename T>
void _clear_list(node<T>*& head){
    //assert(head != nullptr && "cannot clear an empty list");
    node<T>* walker = head;
    while(walker != nullptr){
        node<T>* temp = walker->_next;
        delete walker;
        walker = temp;
    }
    head = nullptr;
}

//_item at this position
template <typename T>
T& _at(node<T>* head, int pos){
    node<T>* walker = head;
    for(int i = 0; i<pos; i++){
        walker = walker->_next;
    }
    return walker->_item;
}


#endif /* LINKEDLISTFUNCTIONSTEMPLATED_H */
