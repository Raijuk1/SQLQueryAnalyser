#ifndef MYSTACK_H
#define MYSTACK_H
#include "../linked_list_functions/linkedlistfunctionsTemplated.h"

template <typename ITEM_TYPE>
class Stack{
public:
    class Iterator{
    public:
        friend class Stack;                 //give access to list to access _ptr
        Iterator(){_ptr = NULL;}            //default ctor
        Iterator(node<ITEM_TYPE>* p):_ptr(p){}      //Point Iterator to where
                                            //  p is pointing to
        ITEM_TYPE operator *(){return _ptr->_item;}    //dereference operator
        bool is_null(){return _ptr == NULL;}            //true if _ptr is NULL
        friend bool operator !=(const Iterator& left,
                                const Iterator& right)  //true if left != right
        {return left._ptr != right._ptr;}

        friend bool operator ==(const Iterator& left,
                                const Iterator& right)  //true if left == right
        {return left._ptr == right._ptr;}


        Iterator& operator++(){                        //member operator:++it
                                                       // or ++it = new_value
            _ptr = _ptr->_next;
            return this;       
        }

        friend Iterator operator++(Iterator& it,
                                   int unused){        //friend operator: it++
            assert(it._ptr!=NULL);
            Iterator hold = it;
            it._ptr = it._ptr->_next;
            return hold;
        }

    private:
        node<ITEM_TYPE>* _ptr;    //pointer being encapsulated
    };

    Stack():_top(nullptr),_size(0){}
    Stack(const Stack<ITEM_TYPE>& copyMe):_top(_copy_list(copyMe._top)),_size(copyMe.size){}
    ~Stack(){_clear_list(_top);}
    Stack<ITEM_TYPE>& operator=(const Stack<ITEM_TYPE>& RHS){
        if(this == &RHS){
            return *this;
        }

        _clear_list(_top);
        
        _top = _copy_list(RHS._top);
        _size = RHS._size;

        return *this;
    }
    ITEM_TYPE top(){return _top->_item;}
    bool empty(){return _top == nullptr;}
    void push(ITEM_TYPE item){
        _size++;
        _insert_head(_top,item);
    }
    ITEM_TYPE pop(){
        assert(_top != nullptr && "ASSERT IN STACK POP CANNOT POP @ NULL");
        _size--;
        ITEM_TYPE item = _delete_node(_top,_top);
        return item;
    }
    template<typename T>
    friend ostream& operator<<(ostream& outs, const Stack<T>& printMe){
        _print_list(printMe._top);
        return outs;
    }
    Iterator begin() const{ return Iterator(_top); }                   //Iterator to the head node
    Iterator end() const{ return Iterator(NULL); }                     //Iterator to NULL
    int size() const { return _size; }

private:
    node<ITEM_TYPE>* _top;
    int _size;
};
#endif /* MYSTACK_H */
