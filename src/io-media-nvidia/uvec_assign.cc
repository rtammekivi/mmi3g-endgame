/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
inline void *operator new(unsigned, void *p) throw() { return p; }

template <class T> struct uv_it {
    T *cur;
    uv_it() {}
    uv_it(T *p) : cur(p) {}
    T &operator*() const { return *cur; }
    uv_it &operator++() { ++cur; return *this; }
    uv_it operator++(int) { return uv_it(cur++); }
    T *const &base() const { return cur; }
};

template <class T> inline bool operator!=(const uv_it<T> &x, const uv_it<T> &y) { return x.base() != y.base(); }

struct uvec {
    unsigned *b, *e, *c;
    uv_it<unsigned> begin() { return uv_it<unsigned>(b); }
    uv_it<unsigned> end() { return uv_it<unsigned>(e); }
    uv_it<const unsigned> begin() const { return uv_it<const unsigned>(b); }
    uv_it<const unsigned> end() const { return uv_it<const unsigned>(e); }
    uv_it<unsigned> erase(uv_it<unsigned> first, uv_it<unsigned> last) __asm__("FUN_080afc40");
    void insert_aux(uv_it<unsigned> pos, const unsigned &x) __asm__("FUN_080afc80");
    void clear() { erase(begin(), end()); }
    void push_back(const unsigned &x)
    {
        if (e != c) {
            new (e) unsigned(x);
            ++e;
        } else
            insert_aux(end(), x);
    }
};

int uvec_assign(uvec *src, uvec *dst) __asm__("FUN_080af4e0");
int uvec_assign(uvec *src, uvec *dst)
{
    dst->clear();
    for (uv_it<unsigned> i = src->begin(); i != src->end(); ++i)
        dst->push_back(*i);
    return 0;
}
