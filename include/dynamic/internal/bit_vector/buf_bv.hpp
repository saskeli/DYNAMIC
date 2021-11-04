#include "bv.hpp"
#include "internal/check.hpp"


namespace bv {

#ifdef VERIFY_BV
typedef simple_bv<16, 16384, 64, true, true, false> bak;
#endif

class movable_bv {
   public:

    //simple_bv<16, 4096, 64, true, true, true>* sup_root;
    bv* sup_root;
#ifdef VERIFY_BV
    bak* bak_root;
#endif

    movable_bv() { 
        sup_root = new bv();
        //sup_root = new simple_bv<16, 4096, 64, true, true, true>(); 
#ifdef VERIFY_BV
        bak_root = new bak();
#endif
    }

    ~movable_bv() { 
        if (sup_root != NULL) {
            delete sup_root; 
#ifdef VERIFY_BV
            delete bak_root;
#endif
        }
    }

    movable_bv(const movable_bv& other) {
        movable_bv o = const_cast<movable_bv&>(other);
        sup_root = o.sup_root;
        o.sup_root = NULL;
#ifdef VERIFY_BV
        bak_root = o.bak_root;
        o.bak_root = NULL;
#endif
    }

    movable_bv(movable_bv& other) {
        sup_root = other.sup_root;
        other.sup_root = NULL;
#ifdef VERIFY_BV
        bak_root = other.bak_root;
        other.bak_root = NULL;
#endif
    }

    movable_bv& operator=(movable_bv other) {
        std::swap(sup_root, other.sup_root);
#ifdef VERIFY_BV
        std::swap(bak_root, other.bak_root);
#endif
        return *this;
    }

    void insert(uint64_t index, bool value) { 
        sup_root->insert(index, value);
#ifdef VERIFY_BV
        uint64_t s = bak_root->size();
        bak_root->insert(index, value); 
        if (!check(sup_root, bak_root, s + 1, 1)) {
            std::cerr << "insert(" << index << ", " << value << ") failed" << std::endl;
            //sup_root->print(false);
            bak_root->print(false);
            assert(false);
        }
#endif
        
    }

    void insert0(uint64_t index) { insert(index, false); }

    void insert1(uint64_t index) { insert(index, true); }

    void push_back(bool val) { insert(sup_root->size(), val); }

    void remove(uint64_t index) { 
        sup_root->remove(index); 
#ifdef VERIFY_BV
        uint64_t s = bak_root->size();
        bak_root->remove(index);
        if (!check(sup_root, bak_root, s - 1, 1)) {
            std::cerr << "remove(" << index << ") failed" << std::endl;
            sup_root->print(false);
            bak_root->print(false);
            assert(false);
        }
#endif
    }

    uint64_t sum() const { 
#ifdef VERIFY_BV
        assert(sup_root->sum() == bak_root->sum());
#endif
        return sup_root->sum(); 
    }

    uint64_t size() const { 
#ifdef VERIFY_BV
        assert(sup_root->size() == bak_root->size());
#endif
        return sup_root->size(); 
    }

    bool at(uint64_t index) const { 
#ifdef VERIFY_BV
        assert(sup_root->size() == bak_root->size());
        assert(size() > index);
        assert(sup_root->at(index) == bak_root->at(index));
#endif
        return sup_root->at(index); 
    }

    uint64_t rank(uint64_t index) const {
        if (index == 0) {
            [[unlikely]] return 0;
        }
#ifdef VERIFY_BV
        assert(sup_root->size() == bak_root->size());
        assert(size() >= index);
        if (sup_root->rank(index) != bak_root->rank(index)) {
            sup_root->print(false);
            bak_root->print(false);
            assert(false);
        }
#endif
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
#ifdef VERIFY_BV
        assert(sum() <= count);
        assert(sup_root->select(count + 1) == bak_root->select(count + 1));
#endif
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
        uint64_t b = size();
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

    void set(uint64_t index, bool value) { 
        sup_root->set(index, value); 
#ifdef VERIFY_BV
        uint64_t s = bak_root->size();
        bak_root->set(index, value);
        if (!check(sup_root, bak_root, s, 1)) {
            std::cerr << "set(" << index << ", " << value << ") failed" << std::endl;
            sup_root->print(false);
            bak_root->print(false);
            assert(false);
        }
#endif
    }

    uint64_t bit_size() const {
        return 8 * sizeof(this) + sup_root->bit_size();
    }
};

}  // namespace bv