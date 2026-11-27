/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct e36 {
    int a[9];
    ~e36() {}
};

struct it36 {
    e36 *cur;
    it36() : cur(0) {}
    explicit it36(e36 *p) : cur(p) {}
    e36 &operator*() const { return *cur; }
    e36 *operator->() const { return cur; }
    it36 &operator++() { ++cur; return *this; }
    e36 *base() const { return cur; }
};

inline bool operator!=(const it36 &x, const it36 &y)
{
    return x.base() != y.base();
}

inline int operator-(const it36 &x, const it36 &y)
{
    return x.base() - y.base();
}

inline e36 *copy_ra(e36 *first, e36 *last, e36 *result)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

inline it36 copy36(it36 first, it36 last, it36 result)
{
    return it36(copy_ra(first.base(), last.base(), result.base()));
}

inline void destroy_one(e36 *p)
{
    p->~e36();
}

inline void destroy36(it36 first, it36 last)
{
    for (; first != last; ++first)
        destroy_one(&*first);
}

struct vec36 {
    e36 *b;
    e36 *e;
    e36 *c;
    it36 end() { return it36(e); }
    it36 erase(it36 first, it36 last)
    {
        it36 i(copy36(last, end(), first));
        destroy36(i, end());
        e = e - (last - first);
        return first;
    }
};

it36 vec36_erase(vec36 *v, it36 first, it36 last) __asm__("FUN_080b55e0");

it36 vec36_erase(vec36 *v, it36 first, it36 last)
{
    return v->erase(first, last);
}
