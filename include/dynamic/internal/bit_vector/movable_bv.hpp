#include "bv.hpp"

namespace bv {

class movable_bv {
   public:

    bv* sup_root;

    movable_bv() { 
        sup_root = new bv(); 
    }

    ~movable_bv() { 
        if (sup_root != NULL) {
            delete sup_root; 
        }
    }

    movable_bv(const movable_bv& other) {
        movable_bv o = const_cast<movable_bv&>(other);
        sup_root = o.sup_root;
        o.sup_root = NULL;
    }

    movable_bv(movable_bv& other) {
        sup_root = other.sup_root;
        other.sup_root = NULL;
    }

    movable_bv& operator=(movable_bv other) {
        std::swap(sup_root, other.sup_root);
        return *this;
    }

    void insert(uint64_t index, bool value) { 
        sup_root->insert(index, value); 
    }

    void insert0(uint64_t index) { insert(index, false); }

    void insert1(uint64_t index) { insert(index, true); }

    void push_back(bool val) { insert(sup_root->size(), val); }

    void remove(uint64_t index) { sup_root->remove(index); }

    uint64_t sum() const { return sup_root->sum(); }

    uint64_t size() const { return sup_root->size(); }

    bool at(uint64_t index) const { return sup_root->at(index); }

    uint64_t rank(uint64_t index) const {
        if (index == 0) {
            [[unlikely]] return 0;
        }
        return sup_root->rank(index);
    }

    uint64_t rank(uint64_t index, bool val) const {
        if (val) {
            return rank(index);
        }
        return rank0(index);
    }

    uint64_t rank1(uint64_t index) const { return rank(index); }

    uint64_t rank0(uint64_t index) const {
        if (index == 0) {
            [[unlikely]] return 0;
        }
        return index - rank(index);
    }

    uint64_t select(uint64_t count) const {
        return sup_root->select(count + 1);
    }

    uint64_t select(uint64_t count, bool val) const {
        if (val) {
            return select(count);
        }
        return select0(count);
    }

    uint64_t select1(uint64_t count) const { return select(count); }

    uint64_t select0(uint64_t count) const {
        count++;
        uint64_t a = 0;
        uint64_t b = sup_root->size();
        while (a < b) {
            uint64_t m = (a + b) / 2;
            if (rank0(m) < count) {
                a = m + 1;
            } else {
                b = m;
            }
        }
        return a - 1;
    }

    void set(uint64_t index, bool value) { sup_root->set(index, value); }

    uint64_t bit_size() const {
        return 8 * sizeof(this) + sup_root->bit_size();
    }
};

}  // namespace bv