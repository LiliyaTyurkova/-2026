#pragma once
#include <iostream>
#include <cassert>
#include <sstream>
#include <string>
#include <memory>
#include "utilate.h"

template <typename T>
class List : public Printable, public Cloneable {
private:
    struct Node {
        T value;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;
    };

    std::shared_ptr<Node> first;
    std::weak_ptr<Node> top;

public:
    List() {
        first = nullptr;
        top.reset();
    }

    ~List() {
        while (first != nullptr) {
            first = first->next;
        }
        top.reset();
    }

    List(const List<T>& prev_list) {
        first = nullptr;
        top.reset();

        std::shared_ptr<Node> current = prev_list.first;
        while (current != nullptr) {
            push_back(current->value);
            current = current->next;
        }
    }

    List<T>& operator=(const List<T>& prev_list) {
        if (this == &prev_list) {
            return *this;
        }
        while (first != nullptr) {
            first = first->next;
        }
        top.reset();

        std::shared_ptr<Node> current = prev_list.first;
        while (current != nullptr) {
            push_back(current->value);
            current = current->next;
        }
        return *this;
    }

    void push_back(T value) {
        std::shared_ptr<Node> newnode = std::make_shared<Node>();
        newnode->value = value;
        newnode->next = nullptr;
        newnode->prev = top;

        std::shared_ptr<Node> top_ptr = top.lock();
        if (top_ptr == nullptr) {
            first = newnode;
        } else {
            top_ptr->next = newnode;
        }
        top = newnode;
    }

    void push_front(T value) {
        std::shared_ptr<Node> newnode = std::make_shared<Node>();
        newnode->value = value;
        newnode->next = first;
        newnode->prev.reset();

        if (first == nullptr) {
            top = newnode;
        } else {
            first->prev = newnode;
        }
        first = newnode;
    }

    T pop_back() {
        std::shared_ptr<Node> top_ptr = top.lock();
        if (top_ptr == nullptr) {
            throw empty();
        }

        T value = top_ptr->value;
        std::shared_ptr<Node> prev_ptr = top_ptr->prev.lock();

        top = prev_ptr;
        if (prev_ptr == nullptr) {
            first = nullptr;
        } else {
            prev_ptr->next = nullptr;
        }

        return value;
    }

    T pop_front() {
        if (first == nullptr) {
            throw empty();
        }

        T value = first->value;
        first = first->next;

        if (first == nullptr) {
            top.reset();
        } else {
            first->prev.reset();
        }

        return value;
    }

    T peek() const {
        std::shared_ptr<Node> top_ptr = top.lock();
        if (top_ptr == nullptr) {
            throw empty();
        }
        return top_ptr->value;
    }

    bool is_Empty() const {
        return first == nullptr;
    }

    int get_size() const {
        int count = 0;
        std::shared_ptr<Node> current = first;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }

    void print() const override {
        std::shared_ptr<Node> current = first;
        while (current != nullptr) {
            std::cout << current->value;
            if (current->next != nullptr) {
                std::cout << ",";
            }
            current = current->next;
        }
    }

    Cloneable* clone() const override {
        return new List<T>(*this);
    }
};
