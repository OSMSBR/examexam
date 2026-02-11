// POLYSET - INLINE VERSIONS (easiest to memorize)

// searchable_array_bag.hpp
#include "searchable_bag.hpp"
#include "array_bag.hpp"

class searchable_array_bag : public array_bag, public searchable_bag {
public:
    searchable_array_bag() : array_bag() {}
    searchable_array_bag(const searchable_array_bag& o) : array_bag(o) {}
    searchable_array_bag& operator=(const searchable_array_bag& o) {
        if(this != &o) array_bag::operator=(o);
        return *this;
    }
    bool has(int item) const {
        for(int i = 0; i < size; i++)
            if(data[i] == item) return true;
        return false;
    }
};


// searchable_tree_bag.hpp
#include "searchable_bag.hpp"
#include "tree_bag.hpp"

class searchable_tree_bag : public tree_bag, public searchable_bag {
public:
    searchable_tree_bag() : tree_bag() {}
    searchable_tree_bag(const searchable_tree_bag& o) : tree_bag(o) {}
    searchable_tree_bag& operator=(const searchable_tree_bag& o) {
        if(this != &o) tree_bag::operator=(o);
        return *this;
    }
    bool has(int item) const {
        node *current = tree;
        while(current) {
            if(item == current->value) return true;
            current = (item > current->value) ? current->r : current->l;
        }
        return false;
    }
};


// set.hpp
#include "bag.hpp"
#include "searchable_bag.hpp"

class set {
private:
    searchable_bag& bag;
public:
    set(searchable_bag& bg) : bag(bg) {}
    ~set() {}
    
    bool has(int item) const { return bag.has(item); }
    void insert(int item) {
        if(!bag.has(item)) bag.insert(item);
    }
    void insert(int *items, int count) {
        for(int i = 0; i < count; i++)
            bag.insert(items[i]);
    }
    void clear() { bag.clear(); }
    void print() const { bag.print(); }
    searchable_bag& get_bag() const { return bag; }
};
