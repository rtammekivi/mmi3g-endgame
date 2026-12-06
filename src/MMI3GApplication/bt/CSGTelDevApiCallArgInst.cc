/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M08488070C1EPv13CBSSMessageId=0x08488070 _ZN9M08498dccC1EPv13CBSSMessageId=0x08498dcc _ZN9M084a038cC1EPv13CBSSMessageId=0x084a038c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

struct M08488070 {
    M08488070(void *api, CBSSMessageId id);
    int m_0[4];
};

struct M08498dcc {
    M08498dcc(void *api, CBSSMessageId id);
    int m_0[4];
};

struct M084a038c {
    M084a038c(void *api, CBSSMessageId id);
    int m_0[4];
};

CBSSHandleT *lookup(void *self, const char *name) __asm__("FUN_08f71c00");
int send(void *self, CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");

extern const CHBTraceInfo t08488334 __asm__("d_09cdcf08");
extern const char m08488334[] __asm__("s_09522c64");
extern const CBSSMessageId i08488334 __asm__("d_09522c98");
extern const char n08488334[] __asm__("s_09522ca0");
extern const char g08488334[] __asm__("s_09522b94");
int call08488334(void *self, const CHBString &a, int b) __asm__("FUN_08488334");

int call08488334(void *self, const CHBString &a, int b)
{
    CHBTrace trace(&t08488334);
    trace.info(m08488334);
    M08488070 msg(self, i08488334);
    CBSSHandleT *handle = lookup(self, n08488334);
    if (handle != 0 && handle->checkStr(g08488334, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t084883f0 __asm__("d_09cdcf20");
extern const char m084883f0[] __asm__("s_09522cbc");
extern const CBSSMessageId i084883f0 __asm__("d_09522cf8");
extern const char n084883f0[] __asm__("s_09522d00");
extern const char g084883f0[] __asm__("s_09522b94");
int call084883f0(void *self, const CHBString &a, int b) __asm__("FUN_084883f0");

int call084883f0(void *self, const CHBString &a, int b)
{
    CHBTrace trace(&t084883f0);
    trace.info(m084883f0);
    M08488070 msg(self, i084883f0);
    CBSSHandleT *handle = lookup(self, n084883f0);
    if (handle != 0 && handle->checkStr(g084883f0, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t08498fc4 __asm__("d_09cdd4e4");
extern const char m08498fc4[] __asm__("s_09526edc");
extern const CBSSMessageId i08498fc4 __asm__("d_09526f08");
extern const char n08498fc4[] __asm__("s_09526f10");
extern const char g08498fc4[] __asm__("s_095255ec");
int call08498fc4(void *self, const int &a, int b) __asm__("FUN_08498fc4");

int call08498fc4(void *self, const int &a, int b)
{
    CHBTrace trace(&t08498fc4);
    trace.info(m08498fc4);
    M08498dcc msg(self, i08498fc4);
    CBSSHandleT *handle = lookup(self, n08498fc4);
    if (handle != 0 && handle->checkInt(g08498fc4, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t08499080 __asm__("d_09cdd4fc");
extern const char m08499080[] __asm__("s_09526f20");
extern const CBSSMessageId i08499080 __asm__("d_09526f50");
extern const char n08499080[] __asm__("s_09526f58");
extern const char g08499080[] __asm__("s_095255ec");
int call08499080(void *self, const int &a, int b) __asm__("FUN_08499080");

int call08499080(void *self, const int &a, int b)
{
    CHBTrace trace(&t08499080);
    trace.info(m08499080);
    M08498dcc msg(self, i08499080);
    CBSSHandleT *handle = lookup(self, n08499080);
    if (handle != 0 && handle->checkInt(g08499080, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t084998ac __asm__("d_09cdd5d4");
extern const char m084998ac[] __asm__("s_095271ac");
extern const CBSSMessageId i084998ac __asm__("d_095271dc");
extern const char n084998ac[] __asm__("s_095271e4");
extern const char g084998ac[] __asm__("s_09526e74");
int call084998ac(void *self, const int &a, int b) __asm__("FUN_084998ac");

int call084998ac(void *self, const int &a, int b)
{
    CHBTrace trace(&t084998ac);
    trace.info(m084998ac);
    M08498dcc msg(self, i084998ac);
    CBSSHandleT *handle = lookup(self, n084998ac);
    if (handle != 0 && handle->checkInt(g084998ac, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t08499b7c __asm__("d_09cdd634");
extern const char m08499b7c[] __asm__("s_095272f8");
extern const CBSSMessageId i08499b7c __asm__("d_0952732c");
extern const char n08499b7c[] __asm__("s_09527334");
extern const char g08499b7c[] __asm__("s_095255ec");
int call08499b7c(void *self, const int &a, int b) __asm__("FUN_08499b7c");

int call08499b7c(void *self, const int &a, int b)
{
    CHBTrace trace(&t08499b7c);
    trace.info(m08499b7c);
    M08498dcc msg(self, i08499b7c);
    CBSSHandleT *handle = lookup(self, n08499b7c);
    if (handle != 0 && handle->checkInt(g08499b7c, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t08499d18 __asm__("d_09cdd664");
extern const char m08499d18[] __asm__("s_09527398");
extern const CBSSMessageId i08499d18 __asm__("d_095273c4");
extern const char n08499d18[] __asm__("s_095273cc");
extern const char g08499d18[] __asm__("s_095255ec");
int call08499d18(void *self, const int &a, int b) __asm__("FUN_08499d18");

int call08499d18(void *self, const int &a, int b)
{
    CHBTrace trace(&t08499d18);
    trace.info(m08499d18);
    M08498dcc msg(self, i08499d18);
    CBSSHandleT *handle = lookup(self, n08499d18);
    if (handle != 0 && handle->checkInt(g08499d18, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t08499fe4 __asm__("d_09cdd6ac");
extern const char m08499fe4[] __asm__("s_09527454");
extern const CBSSMessageId i08499fe4 __asm__("d_0952747c");
extern const char n08499fe4[] __asm__("s_09527484");
extern const char g08499fe4[] __asm__("s_095255ec");
int call08499fe4(void *self, const int &a, int b) __asm__("FUN_08499fe4");

int call08499fe4(void *self, const int &a, int b)
{
    CHBTrace trace(&t08499fe4);
    trace.info(m08499fe4);
    M08498dcc msg(self, i08499fe4);
    CBSSHandleT *handle = lookup(self, n08499fe4);
    if (handle != 0 && handle->checkInt(g08499fe4, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849a31c __asm__("d_09cdd70c");
extern const char m0849a31c[] __asm__("s_0952756c");
extern const CBSSMessageId i0849a31c __asm__("d_0952759c");
extern const char n0849a31c[] __asm__("s_095275a4");
extern const char g0849a31c[] __asm__("s_09525440");
int call0849a31c(void *self, const int &a, int b) __asm__("FUN_0849a31c");

int call0849a31c(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849a31c);
    trace.info(m0849a31c);
    M08498dcc msg(self, i0849a31c);
    CBSSHandleT *handle = lookup(self, n0849a31c);
    if (handle != 0 && handle->checkInt(g0849a31c, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849a3d8 __asm__("d_09cdd724");
extern const char m0849a3d8[] __asm__("s_095275b8");
extern const CBSSMessageId i0849a3d8 __asm__("d_095275e4");
extern const char n0849a3d8[] __asm__("s_095275ec");
extern const char g0849a3d8[] __asm__("s_095253ac");
int call0849a3d8(void *self, const CHBString &a, int b) __asm__("FUN_0849a3d8");

int call0849a3d8(void *self, const CHBString &a, int b)
{
    CHBTrace trace(&t0849a3d8);
    trace.info(m0849a3d8);
    M08498dcc msg(self, i0849a3d8);
    CBSSHandleT *handle = lookup(self, n0849a3d8);
    if (handle != 0 && handle->checkStr(g0849a3d8, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849a578 __asm__("d_09cdd754");
extern const char m0849a578[] __asm__("s_09527640");
extern const CBSSMessageId i0849a578 __asm__("d_0952766c");
extern const char n0849a578[] __asm__("s_09527674");
extern const char g0849a578[] __asm__("s_09525440");
int call0849a578(void *self, const int &a, int b) __asm__("FUN_0849a578");

int call0849a578(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849a578);
    trace.info(m0849a578);
    M08498dcc msg(self, i0849a578);
    CBSSHandleT *handle = lookup(self, n0849a578);
    if (handle != 0 && handle->checkInt(g0849a578, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849a7a0 __asm__("d_09cdd79c");
extern const char m0849a7a0[] __asm__("s_09527720");
extern const CBSSMessageId i0849a7a0 __asm__("d_09527750");
extern const char n0849a7a0[] __asm__("s_09527758");
extern const char g0849a7a0[] __asm__("s_09525074");
int call0849a7a0(void *self, const int &a, int b) __asm__("FUN_0849a7a0");

int call0849a7a0(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849a7a0);
    trace.info(m0849a7a0);
    M08498dcc msg(self, i0849a7a0);
    CBSSHandleT *handle = lookup(self, n0849a7a0);
    if (handle != 0 && handle->checkInt(g0849a7a0, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849a85c __asm__("d_09cdd7b4");
extern const char m0849a85c[] __asm__("s_0952776c");
extern const CBSSMessageId i0849a85c __asm__("d_09527798");
extern const char n0849a85c[] __asm__("s_095277a0");
extern const char g0849a85c[] __asm__("s_09525284");
int call0849a85c(void *self, const int &a, int b) __asm__("FUN_0849a85c");

int call0849a85c(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849a85c);
    trace.info(m0849a85c);
    M08498dcc msg(self, i0849a85c);
    CBSSHandleT *handle = lookup(self, n0849a85c);
    if (handle != 0 && handle->checkInt(g0849a85c, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849abe0 __asm__("d_09cdd814");
extern const char m0849abe0[] __asm__("s_09527894");
extern const CBSSMessageId i0849abe0 __asm__("d_095278bc");
extern const char n0849abe0[] __asm__("s_095278c4");
extern const char g0849abe0[] __asm__("s_09525284");
int call0849abe0(void *self, const int &a, int b) __asm__("FUN_0849abe0");

int call0849abe0(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849abe0);
    trace.info(m0849abe0);
    M08498dcc msg(self, i0849abe0);
    CBSSHandleT *handle = lookup(self, n0849abe0);
    if (handle != 0 && handle->checkInt(g0849abe0, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849ad94 __asm__("d_09cdd844");
extern const char m0849ad94[] __asm__("s_09527918");
extern const CBSSMessageId i0849ad94 __asm__("d_09527944");
extern const char n0849ad94[] __asm__("s_0952794c");
extern const char g0849ad94[] __asm__("s_09525074");
int call0849ad94(void *self, const int &a, int b) __asm__("FUN_0849ad94");

int call0849ad94(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849ad94);
    trace.info(m0849ad94);
    M08498dcc msg(self, i0849ad94);
    CBSSHandleT *handle = lookup(self, n0849ad94);
    if (handle != 0 && handle->checkInt(g0849ad94, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849ae50 __asm__("d_09cdd85c");
extern const char m0849ae50[] __asm__("s_09527960");
extern const CBSSMessageId i0849ae50 __asm__("d_0952798c");
extern const char n0849ae50[] __asm__("s_09527994");
extern const char g0849ae50[] __asm__("s_09524e40");
int call0849ae50(void *self, const int &a, int b) __asm__("FUN_0849ae50");

int call0849ae50(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849ae50);
    trace.info(m0849ae50);
    M08498dcc msg(self, i0849ae50);
    CBSSHandleT *handle = lookup(self, n0849ae50);
    if (handle != 0 && handle->checkInt(g0849ae50, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849af0c __asm__("d_09cdd874");
extern const char m0849af0c[] __asm__("s_095279a8");
extern const CBSSMessageId i0849af0c __asm__("d_095279d4");
extern const char n0849af0c[] __asm__("s_095279dc");
extern const char g0849af0c[] __asm__("s_09525074");
int call0849af0c(void *self, const int &a, int b) __asm__("FUN_0849af0c");

int call0849af0c(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849af0c);
    trace.info(m0849af0c);
    M08498dcc msg(self, i0849af0c);
    CBSSHandleT *handle = lookup(self, n0849af0c);
    if (handle != 0 && handle->checkInt(g0849af0c, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849b1c8 __asm__("d_09cdd8bc");
extern const char m0849b1c8[] __asm__("s_09527a64");
extern const CBSSMessageId i0849b1c8 __asm__("d_09527a8c");
extern const char n0849b1c8[] __asm__("s_09527a94");
extern const char g0849b1c8[] __asm__("s_09525074");
int call0849b1c8(void *self, const int &a, int b) __asm__("FUN_0849b1c8");

int call0849b1c8(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849b1c8);
    trace.info(m0849b1c8);
    M08498dcc msg(self, i0849b1c8);
    CBSSHandleT *handle = lookup(self, n0849b1c8);
    if (handle != 0 && handle->checkInt(g0849b1c8, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849b37c __asm__("d_09cdd8ec");
extern const char m0849b37c[] __asm__("s_09527ae4");
extern const CBSSMessageId i0849b37c __asm__("d_09527b10");
extern const char n0849b37c[] __asm__("s_09527b18");
extern const char g0849b37c[] __asm__("s_09524e40");
int call0849b37c(void *self, const int &a, int b) __asm__("FUN_0849b37c");

int call0849b37c(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849b37c);
    trace.info(m0849b37c);
    M08498dcc msg(self, i0849b37c);
    CBSSHandleT *handle = lookup(self, n0849b37c);
    if (handle != 0 && handle->checkInt(g0849b37c, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849b438 __asm__("d_09cdd904");
extern const char m0849b438[] __asm__("s_09527b2c");
extern const CBSSMessageId i0849b438 __asm__("d_09527b54");
extern const char n0849b438[] __asm__("s_09527b5c");
extern const char g0849b438[] __asm__("s_09524df0");
int call0849b438(void *self, const CHBString &a, int b) __asm__("FUN_0849b438");

int call0849b438(void *self, const CHBString &a, int b)
{
    CHBTrace trace(&t0849b438);
    trace.info(m0849b438);
    M08498dcc msg(self, i0849b438);
    CBSSHandleT *handle = lookup(self, n0849b438);
    if (handle != 0 && handle->checkStr(g0849b438, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849b664 __asm__("d_09cdd94c");
extern const char m0849b664[] __asm__("s_09527bf8");
extern const CBSSMessageId i0849b664 __asm__("d_09527c24");
extern const char n0849b664[] __asm__("s_09527c2c");
extern const char g0849b664[] __asm__("s_09524e40");
int call0849b664(void *self, const int &a, int b) __asm__("FUN_0849b664");

int call0849b664(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849b664);
    trace.info(m0849b664);
    M08498dcc msg(self, i0849b664);
    CBSSHandleT *handle = lookup(self, n0849b664);
    if (handle != 0 && handle->checkInt(g0849b664, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849b720 __asm__("d_09cdd964");
extern const char m0849b720[] __asm__("s_09527c40");
extern const CBSSMessageId i0849b720 __asm__("d_09527c6c");
extern const char n0849b720[] __asm__("s_09527c74");
extern const char g0849b720[] __asm__("s_09524df0");
int call0849b720(void *self, const CHBString &a, int b) __asm__("FUN_0849b720");

int call0849b720(void *self, const CHBString &a, int b)
{
    CHBTrace trace(&t0849b720);
    trace.info(m0849b720);
    M08498dcc msg(self, i0849b720);
    CBSSHandleT *handle = lookup(self, n0849b720);
    if (handle != 0 && handle->checkStr(g0849b720, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t0849b7dc __asm__("d_09cdd97c");
extern const char m0849b7dc[] __asm__("s_09527c84");
extern const CBSSMessageId i0849b7dc __asm__("d_09527cac");
extern const char n0849b7dc[] __asm__("s_09527cb4");
extern const char g0849b7dc[] __asm__("s_09524e40");
int call0849b7dc(void *self, const int &a, int b) __asm__("FUN_0849b7dc");

int call0849b7dc(void *self, const int &a, int b)
{
    CHBTrace trace(&t0849b7dc);
    trace.info(m0849b7dc);
    M08498dcc msg(self, i0849b7dc);
    CBSSHandleT *handle = lookup(self, n0849b7dc);
    if (handle != 0 && handle->checkInt(g0849b7dc, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}

extern const CHBTraceInfo t084a03a8 __asm__("d_09cddad0");
extern const char m084a03a8[] __asm__("s_0952c418");
extern const CBSSMessageId i084a03a8 __asm__("d_0952c438");
extern const char n084a03a8[] __asm__("s_0952c440");
extern const char g084a03a8[] __asm__("s_0952c448");
int chk08f717a8(CBSSHandleT *h, const char *name, const int &a) __asm__("FUN_08f717a8");
int call084a03a8(void *self, const int &a, int b) __asm__("FUN_084a03a8");

int call084a03a8(void *self, const int &a, int b)
{
    CHBTrace trace(&t084a03a8);
    trace.info(m084a03a8);
    M084a038c msg(self, i084a03a8);
    CBSSHandleT *handle = lookup(self, n084a03a8);
    if (handle != 0 && chk08f717a8(handle, g084a03a8, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(self, handle, b, &msg);
}
