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

struct ev36 {
    unsigned long long key;
    int rev;
    int d[6];
};

struct it36 {
    ev36 *cur;
    explicit it36(ev36 *p) : cur(p) {}
    ev36 &operator*() const { return *cur; }
    it36 operator-(const int &n) const { return it36(cur - n); }
    ev36 *base() const { return cur; }
};

inline int operator-(const it36 &x, const it36 &y)
{
    return x.base() - y.base();
}

struct ev36_less {
    bool operator()(const ev36 &a, const ev36 &b) const
    {
        if (a.rev)
            return b.key > a.key;
        return a.key > b.key;
    }
};

void push_heap36(it36 first, int hole, int top, ev36 v, ev36_less c) throw() __asm__("FUN_080b4b60");

inline void push_heap(it36 first, it36 last, ev36_less c)
{
    push_heap36(first, int((last - first) - 1), int(0), ev36(*(last - 1)), c);
}

struct ev36_vec {
    ev36 *b;
    ev36 *e;
    ev36 *c;
    it36 begin() { return it36(b); }
    it36 end() { return it36(e); }
    void insert_aux(it36 pos, const ev36 &x) __asm__("FUN_080b51c0");
    it36 erase(it36 first, it36 last) throw() __asm__("FUN_080b55e0");
    void push_back(const ev36 &x)
    {
        if (e != c) {
            new (e) ev36(x);
            ++e;
        } else
            insert_aux(end(), x);
    }
    void clear() { erase(begin(), end()); }
};

struct ev36_queue {
    ev36_vec c;
    ev36_less comp;
    void push(const ev36 &x)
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

struct au_vbase {
};

struct au_obj : virtual au_vbase {
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12(), v13(), v14();
    virtual void v15(), v16(), v17(), v18(), v19(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27(), v28();
    virtual void v29(), v30(), v31(), v32(), v33(), v34(), v35(), v36(), v37(), v38(), v39(), v40(), v41(), v42();
    virtual void v43(), v44();
    virtual void deliver(const ev36 &e, int f);
    char pad[0x5c];
    int m_flushing;
    char pad2[0xb0 - 0x64];
    ev32_queue m_q32;
    ev36_queue m_q36;
    char pad3[0xdc - 0xd0];
    float m_rate;
    int post32(int a, int b, unsigned long long t);
    int post32(int a, unsigned long long t, int b, int c);
    int post36(int a, int b, unsigned long long t);
    int post36(int a, unsigned long long t, int b, int c);
};
