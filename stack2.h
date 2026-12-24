#pragma once
#include <iostream>
#include <cassert>

#include "mylist.h"
#include "myvector.h"

template <typename T, typename Base>
class Stack2: public Base{
    public:

    void push(T value){
        this -> push_back(value);
    }

    T pop(){
        return this -> pop_back();
    }
    
    T peek() const{
        return Base:: peek();
    }

    bool is_Empty() {
        return Base:: is_Empty();
    }

    int size() const{
        return Base:: get_size();
    }

    void clear(){
        Base :: clear();
    }
};

template <typename T, template <typename> class Base>

void test(T v1, T v2, T v3){
    Stack2<T, Base<T>> st;
    assert(st.is_Empty());

    st.push(v1);
    st.push(v2);
    st.push(v3);

    const Printable* p = &st;
    std:: cout << *p << '\n';

    const Cloneable* c = &st;
    Cloneable* copy = c -> clone();
    assert(copy != nullptr);
    delete copy;

    assert(st.size() == 3);
    assert(st.pop() == v3);
    assert(st.peek() == v2);
    assert(st.pop() == v2);
    assert(st.pop() == v1);
    assert(st.is_Empty());
    std::cout <<"all"<<'\n';
}
