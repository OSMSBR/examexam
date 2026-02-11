# POLYSET - CHEAT SHEET

## 3 Things to Code

### 1️⃣ searchable_array_bag.hpp
**Trick:** Loop check
```cpp
bool has(int item) const {
    for(int i = 0; i < size; i++)
        if(data[i] == item) return true;
    return false;
}
```

### 2️⃣ searchable_tree_bag.hpp  
**Trick:** Left/Right navigation
```cpp
bool has(int item) const {
    node *current = tree;
    while(current) {
        if(item == current->value) return true;
        current = (item > current->value) ? current->r : current->l;
    }
    return false;
}
```
**Remember:** `>` = right, `<` = left, `==` = found

### 3️⃣ set.hpp
**Trick:** One magic line
```cpp
void insert(int item) {
    if(!bag.has(item))  // ← Check first!
        bag.insert(item);
}
```

---

## Constructors (copy-paste template)
```cpp
Class(const Class& o) : parent(o) {}
Class& operator=(const Class& o) {
    if(this != &o) parent::operator=(o);
    return *this;
}
```

## Gotchas
- All inline in .hpp
- .cpp files are empty (just include)
- Include paths: `#include "../given/..."`

## Go-to code
```bash
searchable_array_bag → loop
searchable_tree_bag → while + ternary
set.insert → if(!bag.has())
```  
