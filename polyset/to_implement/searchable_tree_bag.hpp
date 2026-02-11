#include "../given/searchable_bag.hpp"
#include "../given/tree_bag.hpp"

class searchable_tree_bag : public tree_bag, public searchable_bag
{
public:
    searchable_tree_bag() : tree_bag() {}
    
    searchable_tree_bag(const searchable_tree_bag& o) : tree_bag(o) {}
    
    searchable_tree_bag& operator=(const searchable_tree_bag& o)
    {
        if(this != &o)
            tree_bag::operator=(o);
        return *this;
    }
    
    bool has(int item) const
    {
        node *current = tree;
        while(current)
        {
            if(item == current->value)
                return true;
            else if(item > current->value)
                current = current->r;
            else
                current = current->l;
        }
        return false;
    }
};
