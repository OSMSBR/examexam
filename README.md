# EXAM CHEATSHEET - EASIEST & SHORTEST

## What's in here
All the **shortest, simplest, most memorizable** implementations from the exam prep materials.

---

## 1. POLYSET (polyset/)

**Files needed to implement:**
- `searchable_array_bag.hpp` - Linear search in array
- `searchable_array_bag.cpp` - Empty (only include)
- `searchable_tree_bag.hpp` - BST search with while loop
- `searchable_tree_bag.cpp` - Empty (only include)
- `set.hpp` - Wrapper checking `has()` before insert
- `set.cpp` - Empty (only include)

**Key logic:**
- Array: Loop through, find item
- Tree: While loop navigating BST (left/right based on value)
- Set: Stores reference, prevents duplicates

**Everything is INLINE - all in .hpp files!**

---

## 2. VEC2 (vect2/)

**File needed:**
- `vect2.hpp` - Just this one file, everything inline

**Key logic:**
- Store `int data[2]` for x,y
- Implement all operators inline
- Constructors, copy, assignment
- Arithmetic: +, -, * (scalar multiplication)
- Compound: +=, -=, *=
- Increment/Decrement: ++, --, both prefix and postfix
- Comparison: ==, !=
- Unary: +, -
- Stream operator: << for printing

**Everything tested and working with 25 robust tests!**

---

## 3. BIGINT (bigint/)

**Files to study:**
- `bigint.hpp` - Header with interface
- `bigint.cpp` - Implementation (string-based big integer)

**Key logic:**
- Stores number as string
- Addition: Add digit by digit with carry
- Comparison: Compare lengths then digit by digit
- Bit shifts: Add/remove zeros
- Assignment, +=, ==, !=, <, >, <=, >=, <<, >>

---

## Quick Memory Aids

### Polyset
```
searchable_array_bag:  for(int i=0; i<size; i++) if(data[i]==item) return true;
searchable_tree_bag:   node* c=tree; while(c) { if(c->value==item) return true; c = item>c->value ? c->r : c->l; }
set:                   if(!bag.has(item)) bag.insert(item);
```

### Vect2
```
data[2] array, all operators inline
Constructor: data[0]=x; data[1]=y;
operator[]: return data[i];
operator+: vect2(data[0]+o.data[0], data[1]+o.data[1]);
operator++(): ++data[0]; ++data[1]; return *this;
operator++(int): vect2 r=*this; ++data[0]; ++data[1]; return r;
```

### Bigint
```
std::string digits to store number
Add with carry, compare lengths first
Shifts add/remove zeros
```

---

## Compile & Test

### Polyset
```bash
cd polyset
g++ -std=c++11 *.cpp -o test
```

### Vect2
```bash
cd vect2
g++ -std=c++11 -o test_vect2 test_vect2.cpp
./test_vect2
```

### Bigint
```bash
cd bigint
g++ -std=c++11 *.cpp -o test
```

---

## C++11 Requirement
All files use C++11 (nullptr in base classes) - compile with `-std=c++11`

Good luck on the exam! 🎯
