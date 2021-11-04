#include <cinttypes>

namespace bv {

template <class bva, class bvb>
bool check(bva* a, bvb* b, uint64_t size, uint64_t s_offset = 0) {
    if (b->size() != size || a->size() != size) {
        std::cerr << "Invalid size" << std::endl;
        return false;
    }
    for (uint64_t i = 0; i < size; i++) {
        if (a->at(i) != b->at(i)) {
            std::cerr << "a->at(" << i << ") = " << a->at(i) << ", b->at(" << i
                      << ") = " << b->at(i) << std::endl;
            return false;
        }
        if (a->rank(i) != b->rank(i)) {
            std::cerr << "a->rank(" << i << ") = " << a->rank(i) << ", b->rank("
                      << i << ") = " << b->rank(i) << std::endl;
            return false;
        }
    }

    uint64_t ones = a->rank(size);
    if (b->rank(size) != ones) {
        std::cerr << "Unequal number of ones" << std::endl;
        return false;
    }
    for (uint64_t i = 0; i < ones; i++) {
        uint64_t ex = b->select(i + s_offset);
        uint64_t ac = a->select(i + 1);
        if (ex != ac) {
            std::cerr << "select(" << i + 1 << ") should be " << ex << ", was "
                      << ac << std::endl;
            return false;
        }
    }
    return true;
}

}  // namespace bv
