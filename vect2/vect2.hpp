// vect2.hpp - MEMORIZE THIS
#pragma once
#include <iostream>

class vect2 {
    int data[2];
public:
    vect2(int x = 0, int y = 0) { data[0] = x; data[1] = y; }
    vect2(const vect2& o) { data[0] = o.data[0]; data[1] = o.data[1]; }
    vect2& operator=(const vect2& o) 
    {
        if(this != &o) { data[0] = o.data[0]; data[1] = o.data[1]; }
        return *this;
    }
    
    int& operator[](int i) { return data[i]; }
    const int& operator[](int i) const { return data[i]; }
    
    vect2 operator+(const vect2& o) const { return vect2(data[0]+o.data[0], data[1]+o.data[1]); }
    vect2 operator-(const vect2& o) const { return vect2(data[0]-o.data[0], data[1]-o.data[1]); }
    vect2 operator*(int c) const { return vect2(data[0]*c, data[1]*c); }
    vect2 operator+() { return vect2(+data[0], +data[1]); }
    vect2 operator-() { return vect2(-data[0], -data[1]); }
    
    vect2& operator+=(const vect2& o) { data[0]+=o.data[0]; data[1]+=o.data[1]; return *this; }
    vect2& operator-=(const vect2& o) { data[0]-=o.data[0]; data[1]-=o.data[1]; return *this; }
    vect2& operator*=(int c) { data[0]*=c; data[1]*=c; return *this; }
    
    vect2 operator++(int) { vect2 r=*this; ++data[0]; ++data[1]; return r; }
    vect2& operator++() { ++data[0]; ++data[1]; return *this; }
    vect2 operator--(int) { vect2 r=*this; --data[0]; --data[1]; return r; }
    vect2& operator--() { --data[0]; --data[1]; return *this; }
    
    bool operator==(const vect2& o) const { return data[0]==o.data[0] && data[1]==o.data[1]; }
    bool operator!=(const vect2& o) const { return !(*this == o); }
};

std::ostream& operator<<(std::ostream& o, const vect2& v) {
    o << "{" << v[0] << ", " << v[1] << "}"; return o;
}
vect2 operator*(int c, const vect2& v) { return v * c; }
