/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M084a47dcC1EP9B084a47dc13CBSSMessageId=0x084a2588 _ZN9T084a47dcC1ERK9X084a47dc=0x084a4754 _ZN9T084a47dcD1Ev=0x084a2c18 _ZN9M084a48b4C1EP9B084a48b413CBSSMessageId=0x084a2588 _ZN9T084a48b4C1ERK9X084a48b4=0x084a4754 _ZN9T084a48b4D1Ev=0x084a2c18 _ZN9M084a498cC1EP9B084a498c13CBSSMessageId=0x084a2588 _ZN9T084a498cC1ERK9X084a498c=0x084a4754 _ZN9T084a498cD1Ev=0x084a2c18 _ZN9M084c0630C1EP9B084c063013CBSSMessageId=0x084be644 _ZN9T084c0630C1ERK9X084c0630=0x084c05a8 _ZN9T084c0630D1Ev=0x084beb08 _ZN9M084c0708C1EP9B084c070813CBSSMessageId=0x084be644 _ZN9T084c0708C1ERK9X084c0708=0x084c05a8 _ZN9T084c0708D1Ev=0x084beb08 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct CBSSMessageId {
    int id;
    int sub;
};
extern const CHBTraceInfo trace084a47dc __asm__("d_09cddbf0");
extern const char msg084a47dc[] __asm__("s_0952d4d8");
extern const CBSSMessageId id084a47dc __asm__("d_0952d4fc");
extern const char name084a47dc[] __asm__("s_0952d504");
extern const char arg084a47dc[] __asm__("s_0952d050");
struct X084a47dc;
struct T084a47dc {
    T084a47dc(const X084a47dc &a);
    ~T084a47dc();
    char m_d[44];
};
class H084a47dc {
public:
    virtual ~H084a47dc();
    int check(const char *name, const T084a47dc *a) __asm__("FUN_08f71568");
};
class B084a47dc;
class M084a47dc {
public:
    M084a47dc(B084a47dc *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084a47dc {
public:
    int call(const X084a47dc &a, int b) __asm__("FUN_084a47dc");
private:
    H084a47dc *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084a47dc *handle, int a, M084a47dc *msg) __asm__("FUN_08f735c8");
};

int B084a47dc::call(const X084a47dc &a, int b)
{
    CHBTrace trace(&trace084a47dc);
    trace.info(msg084a47dc);
    M084a47dc msg(this, id084a47dc);
    H084a47dc *handle = lookup(name084a47dc);
    if (handle != 0) {
        T084a47dc t(a);
        if (handle->check(arg084a47dc, &t) == 0) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, b, &msg);
}

extern const CHBTraceInfo trace084a48b4 __asm__("d_09cddc08");
extern const char msg084a48b4[] __asm__("s_0952d510");
extern const CBSSMessageId id084a48b4 __asm__("d_0952d530");
extern const char name084a48b4[] __asm__("s_0952d538");
extern const char arg084a48b4[] __asm__("s_0952d050");
struct X084a48b4;
struct T084a48b4 {
    T084a48b4(const X084a48b4 &a);
    ~T084a48b4();
    char m_d[44];
};
class H084a48b4 {
public:
    virtual ~H084a48b4();
    int check(const char *name, const T084a48b4 *a) __asm__("FUN_08f71568");
};
class B084a48b4;
class M084a48b4 {
public:
    M084a48b4(B084a48b4 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084a48b4 {
public:
    int call(const X084a48b4 &a, int b) __asm__("FUN_084a48b4");
private:
    H084a48b4 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084a48b4 *handle, int a, M084a48b4 *msg) __asm__("FUN_08f735c8");
};

int B084a48b4::call(const X084a48b4 &a, int b)
{
    CHBTrace trace(&trace084a48b4);
    trace.info(msg084a48b4);
    M084a48b4 msg(this, id084a48b4);
    H084a48b4 *handle = lookup(name084a48b4);
    if (handle != 0) {
        T084a48b4 t(a);
        if (handle->check(arg084a48b4, &t) == 0) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, b, &msg);
}

extern const CHBTraceInfo trace084a498c __asm__("d_09cddc20");
extern const char msg084a498c[] __asm__("s_0952d540");
extern const CBSSMessageId id084a498c __asm__("d_0952d570");
extern const char name084a498c[] __asm__("s_0952d578");
extern const char arg084a498c[] __asm__("s_0952d050");
struct X084a498c;
struct T084a498c {
    T084a498c(const X084a498c &a);
    ~T084a498c();
    char m_d[44];
};
class H084a498c {
public:
    virtual ~H084a498c();
    int check(const char *name, const T084a498c *a) __asm__("FUN_08f71568");
};
class B084a498c;
class M084a498c {
public:
    M084a498c(B084a498c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084a498c {
public:
    int call(const X084a498c &a, int b) __asm__("FUN_084a498c");
private:
    H084a498c *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084a498c *handle, int a, M084a498c *msg) __asm__("FUN_08f735c8");
};

int B084a498c::call(const X084a498c &a, int b)
{
    CHBTrace trace(&trace084a498c);
    trace.info(msg084a498c);
    M084a498c msg(this, id084a498c);
    H084a498c *handle = lookup(name084a498c);
    if (handle != 0) {
        T084a498c t(a);
        if (handle->check(arg084a498c, &t) == 0) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, b, &msg);
}

extern const CHBTraceInfo trace084c0630 __asm__("d_09cde340");
extern const char msg084c0630[] __asm__("s_09538fc0");
extern const CBSSMessageId id084c0630 __asm__("d_09538fe8");
extern const char name084c0630[] __asm__("s_09538ff0");
extern const char arg084c0630[] __asm__("s_09538b34");
struct X084c0630;
struct T084c0630 {
    T084c0630(const X084c0630 &a);
    ~T084c0630();
    char m_d[44];
};
class H084c0630 {
public:
    virtual ~H084c0630();
    int check(const char *name, const T084c0630 *a) __asm__("FUN_08f71568");
};
class B084c0630;
class M084c0630 {
public:
    M084c0630(B084c0630 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084c0630 {
public:
    int call(const X084c0630 &a, int b) __asm__("FUN_084c0630");
private:
    H084c0630 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084c0630 *handle, int a, M084c0630 *msg) __asm__("FUN_08f735c8");
};

int B084c0630::call(const X084c0630 &a, int b)
{
    CHBTrace trace(&trace084c0630);
    trace.info(msg084c0630);
    M084c0630 msg(this, id084c0630);
    H084c0630 *handle = lookup(name084c0630);
    if (handle != 0) {
        T084c0630 t(a);
        if (handle->check(arg084c0630, &t) == 0) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, b, &msg);
}

extern const CHBTraceInfo trace084c0708 __asm__("d_09cde358");
extern const char msg084c0708[] __asm__("s_09538ff8");
extern const CBSSMessageId id084c0708 __asm__("d_09539020");
extern const char name084c0708[] __asm__("s_09539028");
extern const char arg084c0708[] __asm__("s_09538b34");
struct X084c0708;
struct T084c0708 {
    T084c0708(const X084c0708 &a);
    ~T084c0708();
    char m_d[44];
};
class H084c0708 {
public:
    virtual ~H084c0708();
    int check(const char *name, const T084c0708 *a) __asm__("FUN_08f71568");
};
class B084c0708;
class M084c0708 {
public:
    M084c0708(B084c0708 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084c0708 {
public:
    int call(const X084c0708 &a, int b) __asm__("FUN_084c0708");
private:
    H084c0708 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084c0708 *handle, int a, M084c0708 *msg) __asm__("FUN_08f735c8");
};

int B084c0708::call(const X084c0708 &a, int b)
{
    CHBTrace trace(&trace084c0708);
    trace.info(msg084c0708);
    M084c0708 msg(this, id084c0708);
    H084c0708 *handle = lookup(name084c0708);
    if (handle != 0) {
        T084c0708 t(a);
        if (handle->check(arg084c0708, &t) == 0) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, b, &msg);
}
