/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
inline void *operator new(unsigned, void *p) throw() { return p; }

struct rect16 {
    int a, b, c, d;
};

template <class T> struct norm_it {
    T *cur;
    norm_it(T *p) : cur(p) {}
    T &operator*() const { return *cur; }
    norm_it &operator++() { ++cur; return *this; }
    T *const &base() const { return cur; }
};

template <class T> inline bool operator!=(const norm_it<T> &x, const norm_it<T> &y) { return x.base() != y.base(); }

template <class T> inline bool operator==(const norm_it<T> &x, const norm_it<T> &y) { return x.base() == y.base(); }

template <class T1, class T2> inline void construct(T1 *p, const T2 &v) { new ((void *)p) T1(v); }

rect16 *rect16_ucopy(norm_it<rect16> first, norm_it<rect16> last, rect16 *result) __asm__("FUN_080ac920");
rect16 *rect16_ucopy(norm_it<rect16> first, norm_it<rect16> last, rect16 *result)
{
    rect16 *cur = result;

    for (; first != last; ++cur, ++first)
        construct(&*cur, *first);
    return cur;
}
