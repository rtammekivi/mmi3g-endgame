/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __udivdi3_i4=0x08045bac */
#include <list>

struct ev32 {
    unsigned long long key;
    char d[24];
};

struct ev36 {
    long long key;
    int rev;
    int d[6];
};

template <class T> struct heap_it {
    T *cur;
    heap_it() : cur(0) {}
    explicit heap_it(T *p) : cur(p) {}
    T &operator*() const { return *cur; }
    heap_it operator+(const int &n) const { return heap_it(cur + n); }
    heap_it operator-(const int &n) const { return heap_it(cur - n); }
    T *base() const { return cur; }
};

template <class T> inline int operator-(const heap_it<T> &x, const heap_it<T> &y)
{
    return x.base() - y.base();
}

struct ev32_less {
    bool operator()(const ev32 &a, const ev32 &b) const { return a.key > b.key; }
};

struct ev36_less {
    bool operator()(const ev36 &a, const ev36 &b) const
    {
        if (a.rev)
            return b.key > a.key;
        return a.key > b.key;
    }
};

void adjust_heap32(heap_it<ev32> first, int hole, int len, ev32 v, ev32_less c) __asm__("FUN_080b4e60");
void adjust_heap36(heap_it<ev36> first, int hole, int len, ev36 v, ev36_less c) __asm__("FUN_080b4c60");

inline void pop_heap_aux(heap_it<ev32> first, heap_it<ev32> last, heap_it<ev32> result, ev32 v, ev32_less c)
{
    *result = *first;
    adjust_heap32(first, int(0), int(last - first), v, c);
}

inline void pop_heap_aux(heap_it<ev36> first, heap_it<ev36> last, heap_it<ev36> result, ev36 v, ev36_less c)
{
    *result = *first;
    adjust_heap36(first, int(0), int(last - first), v, c);
}

template <class T, class C> inline void pop_heap(heap_it<T> first, heap_it<T> last, C c)
{
    pop_heap_aux(first, last - 1, last - 1, T(*(last - 1)), c);
}

template <class T> struct heap_vec {
    T *b;
    T *e;
    T *c;
    heap_it<T> begin() { return heap_it<T>(b); }
    heap_it<T> end() { return heap_it<T>(e); }
    bool empty() { return begin().base() == end().base(); }
    T &front() { return *begin(); }
    void pop_back() { --e; }
};

template <class T, class C> struct heap_queue {
    heap_vec<T> c;
    C comp;
    bool empty() { return c.empty(); }
    const T &top() { return c.front(); }
    void pop()
    {
        pop_heap(c.begin(), c.end(), comp);
        c.pop_back();
    }
};

struct au_cmd {
    int type;
    int u[5];
    void *ev;
    int *res;
};

struct au_cmdq {
    char pad[24];
};

int au_cmdq_get(au_cmdq *q, au_cmd *c, int timeout) __asm__("FUN_080b4f60");

struct au_ptm_sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void on_ptm(long long ptm);
};

struct au_thr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int signal(void *ev);
};

struct au_base0 {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual unsigned long long now();
    virtual long long time();
    virtual unsigned long long to_clock(long long t);
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual int wait(int ms);
    virtual void b29();
    virtual void b30();
    virtual void b31();
    virtual void b32();
    virtual void b33();
    virtual void b34();
    virtual void b35();
    virtual void b36();
    virtual void b37();
    virtual void b38();
    virtual void b39();
    virtual void b40();
    virtual void b41();
    virtual void b42();
    virtual void b43();
    virtual void fire_a(ev32 *e, void *v);
    virtual void fire_b(ev36 *e, void *v);
    int x4;
    int x8;
};

struct au_event {
    virtual void e0();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
    virtual void e8();
    virtual void e9();
    virtual void e10();
    virtual void e11();
    virtual void e12();
    virtual int quit();
};

struct au_clock : au_base0, au_event {
    char pad[60];
    au_thr *thr;
    char lock[16];
    int __attribute__((may_alias)) flushing;
    au_cmdq cmdq;
    char pad2[52];
    heap_queue<ev32, ev32_less> q32;
    heap_queue<ev36, ev36_less> q36;
    char pad3[4];
    std::list<au_ptm_sink *> list;
    float rate;
    float dir;
    char pad4[8];
    unsigned long long last;
    int exec(au_cmd *c) __asm__("FUN_080b3360");
    int run();
};

int au_clock::run()
{
    while (!quit()) {
        if (!q36.empty()) {
            ev36 e = q36.top();
            if (now() >= to_clock(e.key)) {
                fire_b(&e, 0);
                q36.pop();
                continue;
            }
        }
        if (!q32.empty()) {
            ev32 e = q32.top();
            if (now() >= e.key) {
                fire_a(&e, 0);
                q32.pop();
                continue;
            }
        }
        au_cmd c;
        if (au_cmdq_get(&cmdq, &c, 0)) {
            int r = exec(&c);
            if (r == 2)
                continue;
            *c.res = r;
            thr->signal(c.ev);
            continue;
        }
        unsigned long long t = now();
        if (!flushing && t - last > 22500) {
            long long p = time();
            for (std::list<au_ptm_sink *>::iterator it = list.begin(); it != list.end(); ++it)
                (*it)->on_ptm(p);
            last = t;
        }
        if (q36.empty() && q32.empty() && flushing) {
            wait(-1);
            continue;
        }
        unsigned long long next = ~0ULL;
        if (!q32.empty() && q32.top().key < next)
            next = q32.top().key;
        if (!q36.empty()) {
            unsigned long long k = to_clock(q36.top().key);
            if (k < next)
                next = k;
        }
        if (last + 22500 < next)
            next = last + 22500;
        unsigned long long t2 = now();
        if (next > t2) {
            unsigned long long d = (next - t2) / 90;
            if (d <= 0xfffffffeULL)
                wait(d);
            else
                wait(-1);
        }
    }
    return 1;
}

bool ev32_after(const ev32 &a, const ev32 &b) __asm__("FUN_080b31c0");
bool ev36_after(const ev36 &a, const ev36 &b) __asm__("FUN_080b31e0");

bool ev32_after(const ev32 &a, const ev32 &b)
{
    return a.key > b.key;
}

bool ev36_after(const ev36 &a, const ev36 &b)
{
    if (a.rev)
        return b.key > a.key;
    return a.key > b.key;
}

extern "C" int au_clock_run(au_clock *c) __asm__("FUN_080b2d20");
int au_clock_run(au_clock *c) __attribute__((alias("_ZN8au_clock3runEv")))
;
