/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
inline void *operator new(unsigned int, void *p) throw()
{
    return p;
}

struct ev32 {
    unsigned long long key;
    int d[6];
};

struct it32 {
    ev32 *cur;
    explicit it32(ev32 *p) : cur(p) {}
    ev32 &operator*() const { return *cur; }
    it32 operator-(const int &n) const { return it32(cur - n); }
    ev32 *base() const { return cur; }
};

inline int operator-(const it32 &x, const it32 &y)
{
    return x.base() - y.base();
}

struct ev32_less {
    bool operator()(const ev32 &a, const ev32 &b) const { return a.key > b.key; }
};

void push_heap32(it32 first, int hole, int top, ev32 v, ev32_less c) throw() __asm__("FUN_080b4da0");

inline void push_heap(it32 first, it32 last, ev32_less c)
{
    push_heap32(first, int((last - first) - 1), int(0), ev32(*(last - 1)), c);
}

struct ev32_vec {
    ev32 *b;
    ev32 *e;
    ev32 *c;
    it32 begin() { return it32(b); }
    it32 end() { return it32(e); }
    void insert_aux(it32 pos, const ev32 &x) __asm__("FUN_080b5720");
    it32 erase(it32 first, it32 last) throw() __asm__("FUN_080b5140");
    void push_back(const ev32 &x)
    {
        if (e != c) {
            new (e) ev32(x);
            ++e;
        } else
            insert_aux(end(), x);
    }
    void clear() { erase(begin(), end()); }
};

struct ev32_queue {
    ev32_vec c;
    ev32_less comp;
    void push(const ev32 &x)
    {
        try {
            c.push_back(x);
            push_heap(c.begin(), c.end(), comp);
        } catch (...) {
            c.clear();
            throw;
        }
    }
};

struct au_obj {
    char pad[0x60];
    int m_flushing;
    char pad2[0xb0 - 0x64];
    ev32_queue m_q32;
    int post32(int a, int b, unsigned long long t);
};



int au_obj::post32(int a, int b, unsigned long long t)
{
    if (m_flushing != 0)
        return 0x80000013;
    ev32 e;
    e.key = t;
    e.d[0] = 0;
    e.d[1] = a;
    e.d[2] = b;
    m_q32.push(e);
    return 2;
}
extern "C" void FUN_080b3d40() __attribute__((alias("_ZN6au_obj6post32Eiiy")));
