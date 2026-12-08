/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M08498dccC1EPv13CBSSMessageId=0x08498dcc */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

struct M08498dcc {
    M08498dcc(void *api, CBSSMessageId id);
    int m_0[4];
};

CBSSHandleT *lookup(void *self, const char *name) __asm__("FUN_08f71c00");
int send(void *self, CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");

extern const CHBTraceInfo t084993f8 __asm__("d_09cdd55c");
extern const char m084993f8[] __asm__("s_09527040");
extern const CBSSMessageId i084993f8 __asm__("d_0952706c");
extern const char n084993f8[] __asm__("s_09527074");
extern const char g0084993f8[] __asm__("s_0952587c");
extern const char g1084993f8[] __asm__("s_09526e74");
extern const char g2084993f8[] __asm__("s_09527088");
extern const char g3084993f8[] __asm__("s_09527094");
int call084993f8(void *self, const int &a, const int &b, const CHBString &c, const CHBString &d, int e) __asm__("FUN_084993f8");

int call084993f8(void *self, const int &a, const int &b, const CHBString &c, const CHBString &d, int e)
{
    CHBTrace trace(&t084993f8);
    trace.info(m084993f8);
    M08498dcc msg(self, i084993f8);
    CBSSHandleT *handle = lookup(self, n084993f8);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->checkInt(g0084993f8, a))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->checkInt(g1084993f8, b))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->checkStr(g2084993f8, c))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->checkStr(g3084993f8, d))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(self, handle, e, &msg);
}

extern const CHBTraceInfo t08499dd4 __asm__("d_09cdd67c");
extern const char m08499dd4[] __asm__("s_095273dc");
extern const CBSSMessageId i08499dd4 __asm__("d_09527404");
extern const char n08499dd4[] __asm__("s_0952740c");
extern const char g008499dd4[] __asm__("s_09525074");
extern const char g108499dd4[] __asm__("s_09525440");
extern const char g208499dd4[] __asm__("s_09525560");
extern const char g308499dd4[] __asm__("s_09524fe8");
int call08499dd4(void *self, const int &a, const int &b, const int &c, const CHBString &d, int e) __asm__("FUN_08499dd4");

int call08499dd4(void *self, const int &a, const int &b, const int &c, const CHBString &d, int e)
{
    CHBTrace trace(&t08499dd4);
    trace.info(m08499dd4);
    M08498dcc msg(self, i08499dd4);
    CBSSHandleT *handle = lookup(self, n08499dd4);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->checkInt(g008499dd4, a))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->checkInt(g108499dd4, b))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->checkInt(g208499dd4, c))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->checkStr(g308499dd4, d))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(self, handle, e, &msg);
}

extern const CHBTraceInfo t0849a634 __asm__("d_09cdd76c");
extern const char m0849a634[] __asm__("s_09527684");
extern const CBSSMessageId i0849a634 __asm__("d_095276b4");
extern const char n0849a634[] __asm__("s_095276bc");
extern const char g00849a634[] __asm__("s_09526690");
extern const char g10849a634[] __asm__("s_09525fd0");
int call0849a634(void *self, const int &a, const int &b, int e) __asm__("FUN_0849a634");

int call0849a634(void *self, const int &a, const int &b, int e)
{
    CHBTrace trace(&t0849a634);
    trace.info(m0849a634);
    M08498dcc msg(self, i0849a634);
    CBSSHandleT *handle = lookup(self, n0849a634);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->checkInt(g00849a634, a))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->checkInt(g10849a634, b))
            ok1 = 1;
        if (!ok1) {
            delete handle;
            handle = 0;
        }
    }
    return send(self, handle, e, &msg);
}

extern const CHBTraceInfo t0849ac9c __asm__("d_09cdd82c");
extern const char m0849ac9c[] __asm__("s_095278d4");
extern const CBSSMessageId i0849ac9c __asm__("d_09527900");
extern const char n0849ac9c[] __asm__("s_09527908");
extern const char g00849ac9c[] __asm__("s_09525074");
extern const char g10849ac9c[] __asm__("s_09526690");
extern const char g20849ac9c[] __asm__("s_09525fd0");
int call0849ac9c(void *self, const int &a, const int &b, const int &c, int e) __asm__("FUN_0849ac9c");

int call0849ac9c(void *self, const int &a, const int &b, const int &c, int e)
{
    CHBTrace trace(&t0849ac9c);
    trace.info(m0849ac9c);
    M08498dcc msg(self, i0849ac9c);
    CBSSHandleT *handle = lookup(self, n0849ac9c);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->checkInt(g00849ac9c, a))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->checkInt(g10849ac9c, b))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->checkInt(g20849ac9c, c))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(self, handle, e, &msg);
}

extern const CHBTraceInfo t0849b284 __asm__("d_09cdd8d4");
extern const char m0849b284[] __asm__("s_09527aa0");
extern const CBSSMessageId i0849b284 __asm__("d_09527acc");
extern const char n0849b284[] __asm__("s_09527ad4");
extern const char g00849b284[] __asm__("s_09524e40");
extern const char g10849b284[] __asm__("s_09526690");
extern const char g20849b284[] __asm__("s_09525fd0");
int call0849b284(void *self, const int &a, const int &b, const int &c, int e) __asm__("FUN_0849b284");

int call0849b284(void *self, const int &a, const int &b, const int &c, int e)
{
    CHBTrace trace(&t0849b284);
    trace.info(m0849b284);
    M08498dcc msg(self, i0849b284);
    CBSSHandleT *handle = lookup(self, n0849b284);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->checkInt(g00849b284, a))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->checkInt(g10849b284, b))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->checkInt(g20849b284, c))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(self, handle, e, &msg);
}

extern const CHBTraceInfo t0849b898 __asm__("d_09cdd994");
extern const char m0849b898[] __asm__("s_09527cc4");
extern const CBSSMessageId i0849b898 __asm__("d_09527cf0");
extern const char n0849b898[] __asm__("s_09527cf8");
extern const char g00849b898[] __asm__("s_09526690");
extern const char g10849b898[] __asm__("s_09525fd0");
int call0849b898(void *self, const int &a, const int &b, int e) __asm__("FUN_0849b898");

int call0849b898(void *self, const int &a, const int &b, int e)
{
    CHBTrace trace(&t0849b898);
    trace.info(m0849b898);
    M08498dcc msg(self, i0849b898);
    CBSSHandleT *handle = lookup(self, n0849b898);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->checkInt(g00849b898, a))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->checkInt(g10849b898, b))
            ok1 = 1;
        if (!ok1) {
            delete handle;
            handle = 0;
        }
    }
    return send(self, handle, e, &msg);
}

