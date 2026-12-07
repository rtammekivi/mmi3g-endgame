/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBString.h"

class CHBMutex12C {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
    int m_[4];
};

struct Guard12C {
    CHBMutex12C *m_m;
    Guard12C(CHBMutex12C *m) : m_m(m) { m_m->lock(); }
    ~Guard12C() { m_m->unlock(); }
};

struct Item12C {
    int m_0;
};

struct Req12C {
    char m_0[20];
    int m_20;
    int m_24;
};

struct Table12C {
    char m_0[16];
    CHBMutex12C m_16;
    Item12C *find(int id) __asm__("FUN_083a8d6c");
    void f083a93fc(const Req12C *req) __asm__("FUN_083a93fc");
};

extern const CHBTraceInfo trace083a93fc __asm__("d_09cd9900");
extern const char textA083a93fc[] __asm__("s_094eba20");
extern const char textB083a93fc[] __asm__("s_094eba38");
void use083a93fc(Item12C *o, int v) __asm__("FUN_083aa970");

void Table12C::f083a93fc(const Req12C *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083a93fc);
    trace.info(textA083a93fc);
    const int *sub = &req->m_20;
    int key = req->m_20;
    Item12C *it = find(key);
    if (it)
        use083a93fc(it, sub[1]);
    else
        trace.warning(textB083a93fc, key);
}

extern const char textA083a9358[] __asm__("s_094eb9d4");
extern const char textB083a9358[] __asm__("s_094eb9ec");
void use083a9358(Item12C *o, int v) __asm__("FUN_083aa98c");

class Table12D : public Table12C {
public:
    void f083a9358(const Req12C *req) __asm__("FUN_083a9358");
    void f083a9958(const Req12C *req) __asm__("FUN_083a9958");
    void f083a9824(const Req12C *req) __asm__("FUN_083a9824");
};

void Table12D::f083a9358(const Req12C *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083a93fc);
    trace.info(textA083a9358);
    const int *sub = &req->m_20;
    int key = req->m_20;
    Item12C *it = find(key);
    if (it)
        use083a9358(it, sub[1]);
    else
        trace.warning(textB083a9358, key);
}

struct Req12E {
    char m_0[20];
    int m_20;
    int m_24;
};

class Table12E : public Table12C {
public:
    void f083a9708(const Req12E *req) __asm__("FUN_083a9708");
    void f083a98c8(const Req12E *req) __asm__("FUN_083a98c8");
    void f083a99ec(const Req12E *req) __asm__("FUN_083a99ec");
    void f083a9798(const Req12E *req) __asm__("FUN_083a9798");
};

extern const char textB083a9708[] __asm__("s_094ebb0c");
void use083a9708(Item12C *o, int v) __asm__("FUN_083aa814");

void Table12E::f083a9708(const Req12E *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083a93fc);
    int key = req->m_24;
    Item12C *it = find(key);
    if (it)
        use083a9708(it, req->m_20);
    else
        trace.warning(textB083a9708, key);
}

extern const char textB083a98c8[] __asm__("s_094ebbbc");
void use083a98c8(Item12C *o, int v) __asm__("FUN_083aa8a8");

void Table12E::f083a98c8(const Req12E *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083a93fc);
    int key = req->m_24;
    Item12C *it = find(key);
    if (it)
        use083a98c8(it, req->m_20);
    else
        trace.warning(textB083a98c8, key);
}

extern const char textB083a9958[] __asm__("s_094ebbe8");
void use083a9958(Item12C *o, int v) __asm__("FUN_083aa844");

void Table12D::f083a9958(const Req12C *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083a93fc);
    const int *sub = &req->m_20;
    int key = req->m_20;
    Item12C *it = find(key);
    if (it)
        use083a9958(it, sub[1]);
    else
        trace.warning(textB083a9958, key);
}

extern const char textA083a99ec[] __asm__("s_094ebc14");
extern const char textB083a99ec[] __asm__("s_094ebc28");
void use083a99ec(Item12C *o, int v) __asm__("FUN_083aa8d8");

void Table12E::f083a99ec(const Req12E *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083a93fc);
    trace.info(textA083a99ec);
    int key = req->m_24;
    Item12C *it = find(key);
    if (it)
        use083a99ec(it, req->m_20);
    else
        trace.warning(textB083a99ec, key);
}

extern const char textB083a9824[] __asm__("s_094ebb68");
extern const char textC083a9824[] __asm__("s_094ebb94");
void use083a9824(Item12C *o, int v) __asm__("FUN_083aa908");

void Table12D::f083a9824(const Req12C *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083a93fc);
    const int *sub = &req->m_20;
    if (req->m_20 != 0) {
        Item12C *it = find(req->m_20);
        if (it)
            use083a9824(it, sub[1]);
        else
            trace.warning(textB083a9824);
    } else
        trace.warning(textC083a9824);
}

extern const char textB083a9798[] __asm__("s_094ebb38");
void use083a9798(Item12C *o, int v) __asm__("FUN_083aa878");

void Table12E::f083a9798(const Req12E *req)
{
    Guard12C g(&m_16);
    int key = req->m_24;
    Item12C *it = find(key);
    if (it)
        use083a9798(it, req->m_20);
    else {
        CHBTrace trace(&trace083a93fc);
        trace.warning(textB083a9798, key);
    }
}

struct Item12G {
    int m_0;
    char m_4[16];
    int m_20;
};

struct Table12G {
    char m_0[16];
    CHBMutex12C m_16;
    Item12G *find(int id) __asm__("FUN_083a8d6c");
    int indexOf(Item12G *const &it) __asm__("FUN_0807be4c");
    void remove(int a, int b) __asm__("FUN_080772e0");
    int f083aa4e0(int key) __asm__("FUN_083aa4e0");
    void f083aa55c(const int *p) __asm__("FUN_083aa55c");
};

extern const CHBTraceInfo trace083aa55c __asm__("d_09cd9918");
extern const char textA083aa55c[] __asm__("s_094ebfb4");

int Table12G::f083aa4e0(int key)
{
    Guard12C g(&m_16);
    Item12G *it = find(key);
    if (it) {
        Item12G *p = it;
        int idx = indexOf(p);
        if (idx >= 0)
            remove(idx, idx);
        (*(void (**)(Item12G *))(*(char **)it + 4))(it);
        return 1;
    }
    return 0;
}

void Table12G::f083aa55c(const int *p)
{
    Guard12C g(&m_16);
    if (*p == 0)
        f083aa4e0(0);
    else {
        Item12G *it = find(0);
        if (it)
            it->m_20 = *p;
        else {
            CHBTrace trace(&trace083aa55c);
            trace.warning(textA083aa55c);
        }
    }
}

struct Sub12H {
    int m_0;
    int m_4;
    CHBString text() const __asm__("FUN_083a8a30");
};

struct Req12H {
    char m_0[20];
    Sub12H m_20;
};

class Table12H : public Table12C {
public:
    void f083aa034(const Req12H *req) __asm__("FUN_083aa034");
};

extern const CHBTraceInfo trace083aa034 __asm__("d_09cd990c");
extern const char textA083aa034[] __asm__("s_094ebe90");
extern const char textB083aa034[] __asm__("s_094ebea4");
extern const char textC083aa034[] __asm__("s_094ebec4");
void use083aa034(Item12C *o, CHBString *s) __asm__("FUN_083aaf64");

void Table12H::f083aa034(const Req12H *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083aa034);
    trace.info(textA083aa034);
    const Sub12H *sub = &req->m_20;
    if (req->m_20.m_0 != 0) {
        Item12C *it = find(req->m_20.m_0);
        if (it) {
            CHBString s = sub->text();
            use083aa034(it, &s);
        } else
            trace.warning(textB083aa034);
    } else
        trace.warning(textC083aa034);
}

struct Req12I {
    char m_0[20];
    int m_20;
};

extern const CHBTraceInfo trace083aa40c __asm__("d_09cd990c");
extern const char textA083aa40c[] __asm__("s_094ebf58");
extern const char textB083aa40c[] __asm__("s_094ebf6c");
extern const char textC083aa40c[] __asm__("s_094ebf90");
void use083aa40c(Item12G *o) __asm__("FUN_083aabd4");

class Table12I : public Table12G {
public:
    void f083aa40c(const Req12I *req) __asm__("FUN_083aa40c");
};

void Table12I::f083aa40c(const Req12I *req)
{
    Guard12C g(&m_16);
    CHBTrace trace(&trace083aa40c);
    trace.info(textA083aa40c);
    if (req->m_20 != 0) {
        Item12G *it = find(req->m_20);
        if (it) {
            use083aa40c(it);
            Item12G *p = it;
            int idx = indexOf(p);
            if (idx >= 0) {
                remove(idx, idx);
                (*(void (**)(Item12G *))(*(char **)it + 4))(it);
            }
        } else
            trace.warning(textB083aa40c);
    } else
        trace.warning(textC083aa40c);
}
