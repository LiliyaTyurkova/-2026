#pragma once
#ifndef UTILATE_H

#define UTILATE_H


#include <iostream>
struct Exception {
    virtual std::string str() { 
        return "Error";
    }
    virtual ~Exception() = default; 
};


struct empty: Exception{
    std:: string str() override{
        return "is empty";
    }
};
//сделать стэк, который будет потомком саморасширяющегося массива, сделать стэк ограниченного размара с новым видом исключения
struct indexisout: Exception{
    std:: string str() override{
        return "index is out of range";
    }
};

class Printable {
public:
    virtual ~Printable() = default;
    virtual void print() const = 0;
};

class Cloneable {
public:
    virtual ~Cloneable() = default;
    virtual Cloneable* clone() const = 0;
};

inline std::ostream& operator<<(std::ostream& os, const Printable& p) {
    p.print();
    return os;
}

#endif