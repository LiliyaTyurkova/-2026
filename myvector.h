#pragma once
#include <iostream>
#include <cassert>
#include <string>
#include "utilate.h"

template <typename T>
class Vector : public Printable, public Cloneable {
    private:
    std::unique_ptr<T[]> arr;
    int size;
    int capacity;

    void resize() {
        capacity *= 2;
        std::unique_ptr<T[]> new_arr = std::make_unique<T[]>(capacity);
        for (int i = 0; i < size; i++) {
            new_arr[i] = arr[i];
        }
        arr = std::move(new_arr);
    }

    public:
    Vector() {
        size = 0;
        capacity = 1;
        arr = std::make_unique<T[]>(capacity);
    }

    Vector(const Vector<T>& prev_vec) {
        size = prev_vec.size;
        capacity = prev_vec.capacity;
        arr = std::make_unique<T[]>(capacity);
        for (int i = 0; i < size; i++) {
            arr[i] = prev_vec.arr[i];
        }
    }// правило пяти

    T&operator[](int index){
        return arr[index];
    }

    const T& operator[] (int index) const{
        return arr[index];
    }
    

    Vector<T>& operator=(const Vector<T>& prev_vec) {
        if (this == &prev_vec) {
            return *this;
        }
        size = prev_vec.size;
        capacity = prev_vec.capacity;
        
        std::unique_ptr<T[]> new_arr = std::make_unique<T[]>(capacity);
        
        for (int i = 0; i < size; i++) {
            new_arr[i] = prev_vec.arr[i];
        }
        arr = std::move(new_arr);
        return *this;
    }

    void push_back(T value) {
        if (size == capacity) {
            resize();
        }
        arr[size++] = value;
    }

    void push_front(T value) {
        if (size == capacity) {
            resize();
        }
        for (int i = size; i > 0; i--) {
            arr[i] = arr[i - 1];
        }
        arr[0] = value;
        size++;
    }

    T pop_back() {
        if (is_Empty()) {
            throw empty();
        }
        return arr[--size];
    }

    T pop_front() {
        if (is_Empty()) {
            throw empty();
        }
        T value = arr[0];
        for (int i = 0; i < size - 1; i++) {
            arr[i] = arr[i + 1];
        }
        size--;
        return value;
    }

    T peek() const {
        if (is_Empty()) {
            throw empty();
        }
        return arr[size - 1];
    }

    bool is_Empty() const {
        return size == 0;
    }

    int get_size() const {
        return size;
    }

    void print() const override {
        std::cout << "Vector: ";

        for (int i = 0; i < size; i++) {
            std::cout << "[" << i << "]";

            if (i < size - 1) {
                std::cout << ", ";
            }
        }
    }

    void clear(){
        size = 0;
    }

    Cloneable* clone() const override {
        return new Vector<T>(*this);
    }
};