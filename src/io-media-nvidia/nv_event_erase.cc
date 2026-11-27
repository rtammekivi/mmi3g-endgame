/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ev32 {
    unsigned long long key;
    int d[6];
    ~ev32() {}
};

struct it32 {
    ev32 *cur;
    it32() : cur(0) {}
    explicit it32(ev32 *p) : cur(p) {}
    ev32 &operator*() const { return *cur; }
    ev32 *operator->() const { return cur; }
    it32 &operator++() { ++cur; return *this; }
    ev32 *base() const { return cur; }
};

inline bool operator!=(const it32 &x, const it32 &y)
{
    return x.base() != y.base();
}

inline int operator-(const it32 &x, const it32 &y)
{
    return x.base() - y.base();
}

inline ev32 *copy_ra(ev32 *first, ev32 *last, ev32 *result)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

inline it32 copy32(it32 first, it32 last, it32 result)
{
    return it32(copy_ra(first.base(), last.base(), result.base()));
}

inline void destroy_one(ev32 *p)
{
    p->~ev32();
}

inline void destroy32(it32 first, it32 last)
{
    for (; first != last; ++first)
        destroy_one(&*first);
}

struct ev32_vec {
    ev32 *b;
    ev32 *e;
    ev32 *c;
    it32 end() { return it32(e); }
    it32 erase(it32 first, it32 last)
    {
        it32 i(copy32(last, end(), first));
        destroy32(i, end());
        e = e - (last - first);
        return first;
    }
};

it32 ev32_erase(ev32_vec *v, it32 first, it32 last) __asm__("FUN_080b5140");

it32 ev32_erase(ev32_vec *v, it32 first, it32 last)
{
    return v->erase(first, last);
}
