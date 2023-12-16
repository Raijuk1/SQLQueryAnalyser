#ifndef MYQUEUE_H
#define MYQUEUE_H
#include "../linked_list_functions/linkedlistfunctionsTemplated.h"

template <typename T>
class Queue
{
public:
    class Iterator{
    public:
        friend class Queue;                               //give access to list to access _ptr
        Iterator(){_ptr = nullptr;}                          //default ctor
        Iterator(node<T>* p):_ptr(p){}                            //Point Iterator to where
                                                          //  p is pointing to
        T operator *(){
            assert(_ptr && "you cannot dereference a nullptr");
            return _ptr->_item;
        }    //dereference operator
        bool is_null(){
            return _ptr == NULL;
        }            //true if _ptr is NULL
        friend bool operator !=(const Iterator& left,
                                const Iterator& right)  //true if left != right
        {
            return (left._ptr != right._ptr);
        }

        friend bool operator ==(const Iterator& left,
                                const Iterator& right)  //true if left == right
        {
            return (left._ptr == right._ptr);
        }


        Iterator& operator++(){                         //member operator:++it
                                                        // or ++it = new_value
            _ptr = _ptr->_next;
            return this;
        }

        friend Iterator operator++(Iterator& it,
                                   int unused){         //friend operator: it++
            Iterator hold = it;
            it._ptr = it._ptr->_next;
            return hold;
        }

    private:
        node<T>* _ptr;                          //pointer being encapsulated
    };

    Queue():_rear(nullptr),_front(nullptr),_size(0){}

    Queue(const Queue<T>& copyMe){
        _front = nullptr;
        _rear = nullptr;
        _rear = _copy_list(_front,copyMe._front);
        _size = copyMe._size;
    }
    ~Queue(){_clear_list(_front);}
    Queue& operator=(const Queue<T>& RHS){
        if(this == &RHS){
            return *this;
        }

        _clear_list(_front);
        _rear = nullptr;

        _rear = _copy_list(_front,RHS._front);
        _size = RHS._size;

        return *this;
    }

    bool empty(){return _front == nullptr;}
    T front(){return _front->_item;}
    T back(){return _rear->_item;}

    void push(T item){
        _rear = _insert_after(_front,_rear,item);
        _size++;
    }
    T pop(){
        assert(_front != nullptr && "ASSERT IN QUEUE POP CANNOT POP @ NULL");
        // T item = _delete_node(_front,_front);
        _size--;
        return _delete_node(_front,_front);
    }

    Iterator begin() const{
        return Iterator(_front);
    }                                     //Iterator to the head node
    Iterator end() const{
        return Iterator();
    }                                       //Iterator to NULL
    void print_pointers(){
        node<T>* print = _front;
        while(print != nullptr){
            cout << *(print->_item);
            print = print->_next;
        }
    }
    int size() const { return _size; }
    template<typename TT>
    friend ostream& operator<<(ostream& outs, const Queue<TT>& printMe);
private:
    node<T>* _front;
    node<T>* _rear;
    int _size;
};


template <typename TT>
inline ostream &operator<<(ostream &outs, const Queue<TT> &printMe)
{
    // TODO: insert return statement here
    _print_list(printMe._front);
    return outs;
}

#endif /* MYQUEUE_H */
