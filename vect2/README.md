# VEC2 - CHEAT SHEET

## Data
```cpp
int data[2];  // data[0]=x, data[1]=y
```

## Go-To Code Blocks

### Constructor
```cpp
vect2(int x = 0, int y = 0) { data[0] = x; data[1] = y; }
```

### Copy & Assign (template)
```cpp
vect2(const vect2& o) { data[0] = o.data[0]; data[1] = o.data[1]; }
vect2& operator=(const vect2& o) {
    if(this != &o) { data[0] = o.data[0]; data[1] = o.data[1]; }
    return *this;
}
```

### operator[]
```cpp
int& operator[](int i) { return data[i]; }
const int& operator[](int i) const { return data[i]; }
```

### Arithmetic (Template)
```cpp
// Addition: both components
vect2 operator+(const vect2& o) const {
    return vect2(data[0]+o.data[0], data[1]+o.data[1]);
}

// Subtraction: both components
vect2 operator-(const vect2& o) const {
    return vect2(data[0]-o.data[0], data[1]-o.data[1]);
}

// Multiply scalar: both components
vect2 operator*(int c) const {
    return vect2(data[0]*c, data[1]*c);
}

// Unary: both components
vect2 operator-() { return vect2(-data[0], -data[1]); }
```

### Increment (KEY DIFFERENCE)
```cpp
// Prefix: modify then return reference
vect2& operator++() { ++data[0]; ++data[1]; return *this; }

// Postfix: save old, modify, return old
vect2 operator++(int) { 
    vect2 r=*this; ++data[0]; ++data[1]; return r; 
}
```

### Compound (return reference)
```cpp
vect2& operator+=(const vect2& o) { 
    data[0]+=o.data[0]; data[1]+=o.data[1]; return *this; 
}
```

### Comparison
```cpp
bool operator==(const vect2& o) const { 
    return data[0]==o.data[0] && data[1]==o.data[1]; 
}
bool operator!=(const vect2& o) const { return !(*this == o); }
```

### Print & Friend
```cpp
std::ostream& operator<<(std::ostream& o, const vect2& v) {
    o << "{" << v[0] << ", " << v[1] << "}"; return o;
}
vect2 operator*(int c, const vect2& v) { return v * c; }
```

## Tricks to Remember
1. **Postfix:** Save original FIRST
2. **Compound:** Always return `*this` reference
3. **Operators that work on BOTH:** +, -, *, ++, --, ==
4. **Use array:** data[0] for x, data[1] for y
5. **Print:** "{x, y}" format with spaces
