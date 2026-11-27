/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ev36 {
    long long key;
    int rev;
    int d[6];
};

struct it36 {
    ev36 *cur;
    it36() : cur(0) {}
    explicit it36(ev36 *p) : cur(p) {}
    ev36 &operator*() const { return *cur; }
    it36 operator+(const int &n) const { return it36(cur + n); }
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

void adjust_heap36(it36 first, int hole, int len, ev36 v, ev36_less c) __asm__("FUN_080b4c60");

inline void pop_heap_aux(it36 first, it36 last, it36 result, ev36 v, ev36_less c)
{
    *result = *first;
    adjust_heap36(first, int(0), int(last - first), v, c);
}

inline void pop_heap36(it36 first, it36 last, ev36_less c)
{
    pop_heap_aux(first, last - 1, last - 1, ev36(*(last - 1)), c);
}

struct ev36_vec {
    ev36 *b;
    ev36 *e;
    ev36 *c;
    it36 begin() { return it36(b); }
    it36 end() { return it36(e); }
    bool empty() { return begin().base() == end().base(); }
    ev36 &front() { return *begin(); }
    void pop_back() { --e; }
};

struct ev36_queue {
    ev36_vec c;
    ev36_less comp;
    bool empty() { return c.empty(); }
    const ev36 &top() { return c.front(); }
    void pop()
    {
        pop_heap36(c.begin(), c.end(), comp);
        c.pop_back();
    }
};

struct au_obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void post(ev36 *e, int code);
    char pad[92];
    int flushing;
    char pad2[92];
    ev36_queue q;
};

int au_event_flush(au_obj *self) __asm__("FUN_080b3560");

int au_event_flush(au_obj *self)
{
    self->flushing = 1;
    while (!self->q.empty()) {
        ev36 e = self->q.top();
        self->post(&e, 0x80000013);
        self->q.pop();
    }
    return 0;
}
