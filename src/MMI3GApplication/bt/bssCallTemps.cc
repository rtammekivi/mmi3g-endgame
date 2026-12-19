/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M08488884C1EP9B0848888413CBSSMessageId=0x08488070 _ZN10T008488884C1ERK10X008488884=0x08488848 _ZN10T008488884D1Ev=0x08487c18 _ZN9M084a349cC1EP9B084a349c13CBSSMessageId=0x084a2588 _ZN10T0084a349cC1ERK10X0084a349c=0x084a3460 _ZN10T0084a349cD1Ev=0x084a1e20 _ZN9M08488a20C1EP9B08488a2013CBSSMessageId=0x08488070 _ZN10T008488a20C1ERK10X008488a20=0x084889e4 _ZN10T008488a20D1Ev=0x084879b4 _ZN9M084bf1d8C1EP9B084bf1d813CBSSMessageId=0x084be644 _ZN10T0084bf1d8C1ERK10X0084bf1d8=0x084bf19c _ZN10T0084bf1d8D1Ev=0x084bdfe8 _ZN9M084bf42cC1EP9B084bf42c13CBSSMessageId=0x084be644 _ZN10T0084bf42cC1ERK10X0084bf42c=0x084bf354 _ZN10T0084bf42cD1Ev=0x084bde70 _ZN10T1084bf42cC1ERK10X1084bf42c=0x084bf3f0 _ZN10T1084bf42cD1Ev=0x084bdd84 _ZN9M084a3638C1EP9B084a363813CBSSMessageId=0x084a2588 _ZN10T0084a3638C1ERK10X0084a3638=0x084a33c4 _ZN10T0084a3638D1Ev=0x084a1c84 _ZN10T1084a3638C1ERK10X1084a3638=0x084a35fc _ZN10T1084a3638D1Ev=0x084a1ca4 _ZN9M084bf5dcC1EP9B084bf5dc13CBSSMessageId=0x084be644 _ZN10T0084bf5dcC1ERK10X0084bf5dc=0x084bf3f0 _ZN10T0084bf5dcD1Ev=0x084bdd84 _ZN10T1084bf5dcC1ERK10X1084bf5dc=0x084bf5a0 _ZN10T1084bf5dcD1Ev=0x084bdda4 _ZN9M084b63c4C1EP9B084b63c413CBSSMessageId=0x084b0b0c _ZN10T0084b63c4C1ERK10X0084b63c4=0x084b2a98 _ZN10T0084b63c4D1Ev=0x084ad450 _ZN10T1084b63c4C1ERK10X1084b63c4=0x084b2bd0 _ZN10T1084b63c4D1Ev=0x084ad5e8 _ZN10T2084b63c4C1ERK10X2084b63c4=0x084b6184 _ZN10T2084b63c4D1Ev=0x084b2494 */
#include "CHBTrace.h"

struct CBSSMessageId {
    int id;
    int sub;
};

extern const CHBTraceInfo trace08488884 __asm__("d_09cdcf38");
extern const char msg08488884[] __asm__("s_09522e2c");
extern const CBSSMessageId id08488884 __asm__("d_09522e64");
extern const char name08488884[] __asm__("s_09522e6c");
extern const char arg0_08488884[] __asm__("s_09522b94");
extern const char arg1_08488884[] __asm__("s_09522e88");
struct X008488884;
struct T008488884 {
    T008488884(const X008488884 &a);
    ~T008488884();
    char m_d[12];
};
class H08488884 {
public:
    virtual ~H08488884();
    int check_08f71680(const char *name, int ) __asm__("FUN_08f71680");
    int check_08f7161c(const char *name, const T008488884 *) __asm__("FUN_08f7161c");
};
class B08488884;
class M08488884 {
public:
    M08488884(B08488884 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08488884 {
public:
    int call(int a1, const X008488884 &a2, int a3) __asm__("FUN_08488884");
private:
    H08488884 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H08488884 *handle, int a, M08488884 *msg) __asm__("FUN_08f735c8");
};
int B08488884::call(int a1, const X008488884 &a2, int a3)
{
    CHBTrace trace(&trace08488884);
    trace.info(msg08488884);
    M08488884 msg(this, id08488884);
    H08488884 *handle = lookup(name08488884);
    if (handle != 0) {
        T008488884 t0(a2);
        int ok0 = 0;
        if (handle->check_08f71680(arg0_08488884, a1))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check_08f7161c(arg1_08488884, &t0))
            ok1 = 1;
        if (!ok1) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, a3, &msg);
}


extern const CHBTraceInfo trace084a349c __asm__("d_09cddb90");
extern const char msg084a349c[] __asm__("s_0952d310");
extern const CBSSMessageId id084a349c __asm__("d_0952d334");
extern const char name084a349c[] __asm__("s_0952d33c");
extern const char arg0_084a349c[] __asm__("s_0952cec8");
extern const char arg1_084a349c[] __asm__("s_0952d34c");
struct X0084a349c;
struct T0084a349c {
    T0084a349c(const X0084a349c &a);
    ~T0084a349c();
    char m_d[12];
};
class H084a349c {
public:
    virtual ~H084a349c();
    int check_08f716c8(const char *name, int ) __asm__("FUN_08f716c8");
    int check_08f7161c(const char *name, const T0084a349c *) __asm__("FUN_08f7161c");
};
class B084a349c;
class M084a349c {
public:
    M084a349c(B084a349c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084a349c {
public:
    int call(int a1, const X0084a349c &a2, int a3) __asm__("FUN_084a349c");
private:
    H084a349c *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084a349c *handle, int a, M084a349c *msg) __asm__("FUN_08f735c8");
};
int B084a349c::call(int a1, const X0084a349c &a2, int a3)
{
    CHBTrace trace(&trace084a349c);
    trace.info(msg084a349c);
    M084a349c msg(this, id084a349c);
    H084a349c *handle = lookup(name084a349c);
    if (handle != 0) {
        T0084a349c t0(a2);
        int ok0 = 0;
        if (handle->check_08f716c8(arg0_084a349c, a1))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check_08f7161c(arg1_084a349c, &t0))
            ok1 = 1;
        if (!ok1) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, a3, &msg);
}


extern const CHBTraceInfo trace08488a20 __asm__("d_09cdcf80");
extern const char msg08488a20[] __asm__("s_09522e94");
extern const CBSSMessageId id08488a20 __asm__("d_09522ec8");
extern const char name08488a20[] __asm__("s_09522ed0");
extern const char arg0_08488a20[] __asm__("s_09522b94");
extern const char arg1_08488a20[] __asm__("s_09522eec");
extern const char arg2_08488a20[] __asm__("s_09522ef8");
struct X008488a20;
struct T008488a20 {
    T008488a20(const X008488a20 &a);
    ~T008488a20();
    char m_d[12];
};
class H08488a20 {
public:
    virtual ~H08488a20();
    int check_08f71680(const char *name, int ) __asm__("FUN_08f71680");
    int check_08f7161c(const char *name, const T008488a20 *) __asm__("FUN_08f7161c");
};
class B08488a20;
class M08488a20 {
public:
    M08488a20(B08488a20 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08488a20 {
public:
    int call(int a1, int a2, const X008488a20 &a3, int a4) __asm__("FUN_08488a20");
private:
    H08488a20 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H08488a20 *handle, int a, M08488a20 *msg) __asm__("FUN_08f735c8");
};
int B08488a20::call(int a1, int a2, const X008488a20 &a3, int a4)
{
    CHBTrace trace(&trace08488a20);
    trace.info(msg08488a20);
    M08488a20 msg(this, id08488a20);
    H08488a20 *handle = lookup(name08488a20);
    if (handle != 0) {
        T008488a20 t0(a3);
        int ok0 = 0;
        if (handle->check_08f71680(arg0_08488a20, a1))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check_08f71680(arg1_08488a20, a2))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check_08f7161c(arg2_08488a20, &t0))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, a4, &msg);
}


extern const CHBTraceInfo trace084bf1d8 __asm__("d_09cde2e0");
extern const char msg084bf1d8[] __asm__("s_09538db0");
extern const CBSSMessageId id084bf1d8 __asm__("d_09538ddc");
extern const char name084bf1d8[] __asm__("s_09538de4");
extern const char arg0_084bf1d8[] __asm__("s_09538a64");
extern const char arg1_084bf1d8[] __asm__("d_09538df4");
extern const char arg2_084bf1d8[] __asm__("s_09538df8");
struct X0084bf1d8;
struct T0084bf1d8 {
    T0084bf1d8(const X0084bf1d8 &a);
    ~T0084bf1d8();
    char m_d[12];
};
class H084bf1d8 {
public:
    virtual ~H084bf1d8();
    int check_08f7161c(const char *name, const T0084bf1d8 *) __asm__("FUN_08f7161c");
    int check_08f71680(const char *name, int ) __asm__("FUN_08f71680");
};
class B084bf1d8;
class M084bf1d8 {
public:
    M084bf1d8(B084bf1d8 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084bf1d8 {
public:
    int call(const X0084bf1d8 &a1, int a2, int a3, int a4) __asm__("FUN_084bf1d8");
private:
    H084bf1d8 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084bf1d8 *handle, int a, M084bf1d8 *msg) __asm__("FUN_08f735c8");
};
int B084bf1d8::call(const X0084bf1d8 &a1, int a2, int a3, int a4)
{
    CHBTrace trace(&trace084bf1d8);
    trace.info(msg084bf1d8);
    M084bf1d8 msg(this, id084bf1d8);
    H084bf1d8 *handle = lookup(name084bf1d8);
    if (handle != 0) {
        T0084bf1d8 t0(a1);
        int ok0 = 0;
        if (handle->check_08f7161c(arg0_084bf1d8, &t0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check_08f71680(arg1_084bf1d8, a2))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check_08f71680(arg2_084bf1d8, a3))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, a4, &msg);
}


extern const CHBTraceInfo trace084bf42c __asm__("d_09cde310");
extern const char msg084bf42c[] __asm__("s_09538e00");
extern const CBSSMessageId id084bf42c __asm__("d_09538e30");
extern const char name084bf42c[] __asm__("s_09538e38");
extern const char arg0_084bf42c[] __asm__("s_09538b34");
extern const char arg1_084bf42c[] __asm__("s_09538e48");
struct X0084bf42c;
struct T0084bf42c {
    T0084bf42c(const X0084bf42c &a);
    ~T0084bf42c();
    char m_d[12];
};
struct X1084bf42c;
struct T1084bf42c {
    T1084bf42c(const X1084bf42c &a);
    ~T1084bf42c();
    char m_d[12];
};
class H084bf42c {
public:
    virtual ~H084bf42c();
    int check_08f7161c(const char *name, const T0084bf42c *) __asm__("FUN_08f7161c");
    int check_08f7161c(const char *name, const T1084bf42c *) __asm__("FUN_08f7161c");
};
class B084bf42c;
class M084bf42c {
public:
    M084bf42c(B084bf42c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084bf42c {
public:
    int call(const X0084bf42c &a1, const X1084bf42c &a2, int a3) __asm__("FUN_084bf42c");
private:
    H084bf42c *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084bf42c *handle, int a, M084bf42c *msg) __asm__("FUN_08f735c8");
};
int B084bf42c::call(const X0084bf42c &a1, const X1084bf42c &a2, int a3)
{
    CHBTrace trace(&trace084bf42c);
    trace.info(msg084bf42c);
    M084bf42c msg(this, id084bf42c);
    H084bf42c *handle = lookup(name084bf42c);
    if (handle != 0) {
        T0084bf42c t0(a1);
        T1084bf42c t1(a2);
        int ok0 = 0;
        if (handle->check_08f7161c(arg0_084bf42c, &t0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check_08f7161c(arg1_084bf42c, &t1))
            ok1 = 1;
        if (!ok1) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, a3, &msg);
}


extern const CHBTraceInfo trace084a3638 __asm__("d_09cddba8");
extern const char msg084a3638[] __asm__("s_0952d358");
extern const CBSSMessageId id084a3638 __asm__("d_0952d378");
extern const char name084a3638[] __asm__("s_0952d380");
extern const char arg0_084a3638[] __asm__("s_0952d048");
extern const char arg1_084a3638[] __asm__("s_0952d050");
extern const char arg2_084a3638[] __asm__("s_0952ceb8");
struct X0084a3638;
struct T0084a3638 {
    T0084a3638(const X0084a3638 &a);
    ~T0084a3638();
    char m_d[12];
};
struct X1084a3638;
struct T1084a3638 {
    T1084a3638(const X1084a3638 &a);
    ~T1084a3638();
    char m_d[12];
};
class H084a3638 {
public:
    virtual ~H084a3638();
    int check_08f716c8(const char *name, int ) __asm__("FUN_08f716c8");
    int check_08f7161c(const char *name, const T0084a3638 *) __asm__("FUN_08f7161c");
    int check_08f7161c(const char *name, const T1084a3638 *) __asm__("FUN_08f7161c");
};
class B084a3638;
class M084a3638 {
public:
    M084a3638(B084a3638 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084a3638 {
public:
    int call(int a1, const X0084a3638 &a2, const X1084a3638 &a3, int a4) __asm__("FUN_084a3638");
private:
    H084a3638 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084a3638 *handle, int a, M084a3638 *msg) __asm__("FUN_08f735c8");
};
int B084a3638::call(int a1, const X0084a3638 &a2, const X1084a3638 &a3, int a4)
{
    CHBTrace trace(&trace084a3638);
    trace.info(msg084a3638);
    M084a3638 msg(this, id084a3638);
    H084a3638 *handle = lookup(name084a3638);
    if (handle != 0) {
        T0084a3638 t0(a2);
        T1084a3638 t1(a3);
        int ok0 = 0;
        if (handle->check_08f716c8(arg0_084a3638, a1))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check_08f7161c(arg1_084a3638, &t0))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check_08f7161c(arg2_084a3638, &t1))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, a4, &msg);
}


extern const CHBTraceInfo trace084bf5dc __asm__("d_09cde328");
extern const char msg084bf5dc[] __asm__("s_09538e54");
extern const CBSSMessageId id084bf5dc __asm__("d_09538e80");
extern const char name084bf5dc[] __asm__("s_09538e88");
extern const char arg0_084bf5dc[] __asm__("s_09538c68");
extern const char arg1_084bf5dc[] __asm__("s_09538e48");
extern const char arg2_084bf5dc[] __asm__("s_09538e98");
struct X0084bf5dc;
struct T0084bf5dc {
    T0084bf5dc(const X0084bf5dc &a);
    ~T0084bf5dc();
    char m_d[12];
};
struct X1084bf5dc;
struct T1084bf5dc {
    T1084bf5dc(const X1084bf5dc &a);
    ~T1084bf5dc();
    char m_d[12];
};
class H084bf5dc {
public:
    virtual ~H084bf5dc();
    int check_08f716c8(const char *name, int ) __asm__("FUN_08f716c8");
    int check_08f7161c(const char *name, const T0084bf5dc *) __asm__("FUN_08f7161c");
    int check_08f7161c(const char *name, const T1084bf5dc *) __asm__("FUN_08f7161c");
};
class B084bf5dc;
class M084bf5dc {
public:
    M084bf5dc(B084bf5dc *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084bf5dc {
public:
    int call(int a1, const X0084bf5dc &a2, const X1084bf5dc &a3, int a4) __asm__("FUN_084bf5dc");
private:
    H084bf5dc *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084bf5dc *handle, int a, M084bf5dc *msg) __asm__("FUN_08f735c8");
};
int B084bf5dc::call(int a1, const X0084bf5dc &a2, const X1084bf5dc &a3, int a4)
{
    CHBTrace trace(&trace084bf5dc);
    trace.info(msg084bf5dc);
    M084bf5dc msg(this, id084bf5dc);
    H084bf5dc *handle = lookup(name084bf5dc);
    if (handle != 0) {
        T0084bf5dc t0(a2);
        T1084bf5dc t1(a3);
        int ok0 = 0;
        if (handle->check_08f716c8(arg0_084bf5dc, a1))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check_08f7161c(arg1_084bf5dc, &t0))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check_08f7161c(arg2_084bf5dc, &t1))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, a4, &msg);
}


extern const CHBTraceInfo trace084b63c4 __asm__("d_09cde070");
extern const char msg084b63c4[] __asm__("s_095344b0");
extern const CBSSMessageId id084b63c4 __asm__("d_095344d8");
extern const char name084b63c4[] __asm__("s_095344e0");
extern const char arg0_084b63c4[] __asm__("s_09533234");
extern const char arg1_084b63c4[] __asm__("s_095330fc");
extern const char arg2_084b63c4[] __asm__("s_095344f0");
extern const char arg3_084b63c4[] __asm__("s_09533088");
struct X0084b63c4;
struct T0084b63c4 {
    T0084b63c4(const X0084b63c4 &a);
    ~T0084b63c4();
    char m_d[12];
};
struct X1084b63c4;
struct T1084b63c4 {
    T1084b63c4(const X1084b63c4 &a);
    ~T1084b63c4();
    char m_d[12];
};
struct X2084b63c4;
struct T2084b63c4 {
    T2084b63c4(const X2084b63c4 &a);
    ~T2084b63c4();
    char m_d[44];
};
class H084b63c4 {
public:
    virtual ~H084b63c4();
    int check_08f7161c(const char *name, const T0084b63c4 *) __asm__("FUN_08f7161c");
    int check_08f7161c(const char *name, const T1084b63c4 *) __asm__("FUN_08f7161c");
    int check_08f71680(const char *name, int ) __asm__("FUN_08f71680");
    int check_08f71568(const char *name, const T2084b63c4 *) __asm__("FUN_08f71568");
};
class B084b63c4;
class M084b63c4 {
public:
    M084b63c4(B084b63c4 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084b63c4 {
public:
    int call(const X0084b63c4 &a1, const X1084b63c4 &a2, int a3, const X2084b63c4 &a4, int a5) __asm__("FUN_084b63c4");
private:
    H084b63c4 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084b63c4 *handle, int a, M084b63c4 *msg) __asm__("FUN_08f735c8");
};
int B084b63c4::call(const X0084b63c4 &a1, const X1084b63c4 &a2, int a3, const X2084b63c4 &a4, int a5)
{
    CHBTrace trace(&trace084b63c4);
    trace.info(msg084b63c4);
    M084b63c4 msg(this, id084b63c4);
    H084b63c4 *handle = lookup(name084b63c4);
    if (handle != 0) {
        T0084b63c4 t0(a1);
        T1084b63c4 t1(a2);
        T2084b63c4 t2(a4);
        int ok0 = 0;
        if (handle->check_08f7161c(arg0_084b63c4, &t0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check_08f7161c(arg1_084b63c4, &t1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check_08f71680(arg2_084b63c4, a3))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->check_08f71568(arg3_084b63c4, &t2))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, a5, &msg);
}

