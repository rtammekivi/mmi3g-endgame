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

extern const CHBTraceInfo t08499968 __asm__("d_09cdd5ec");
extern const char m08499968[] __asm__("s_095271fc");
extern const CBSSMessageId i08499968 __asm__("d_09527228");
extern const char n08499968[] __asm__("s_09527230");
int call08499968(void *self, int b) __asm__("FUN_08499968");

int call08499968(void *self, int b)
{
    CHBTrace trace(&t08499968);
    trace.info(m08499968);
    M08498dcc msg(self, i08499968);
    return send(self, lookup(self, n08499968), b, &msg);
}

extern const CHBTraceInfo t084999f4 __asm__("d_09cdd604");
extern const char m084999f4[] __asm__("s_09527244");
extern const CBSSMessageId i084999f4 __asm__("d_09527274");
extern const char n084999f4[] __asm__("s_0952727c");
int call084999f4(void *self, int b) __asm__("FUN_084999f4");

int call084999f4(void *self, int b)
{
    CHBTrace trace(&t084999f4);
    trace.info(m084999f4);
    M08498dcc msg(self, i084999f4);
    return send(self, lookup(self, n084999f4), b, &msg);
}

extern const CHBTraceInfo t0849a290 __asm__("d_09cdd6f4");
extern const char m0849a290[] __asm__("s_0952751c");
extern const CBSSMessageId i0849a290 __asm__("d_0952754c");
extern const char n0849a290[] __asm__("s_09527554");
int call0849a290(void *self, int b) __asm__("FUN_0849a290");

int call0849a290(void *self, int b)
{
    CHBTrace trace(&t0849a290);
    trace.info(m0849a290);
    M08498dcc msg(self, i0849a290);
    return send(self, lookup(self, n0849a290), b, &msg);
}

extern const CHBTraceInfo t0849a714 __asm__("d_09cdd784");
extern const char m0849a714[] __asm__("s_095276d0");
extern const CBSSMessageId i0849a714 __asm__("d_09527700");
extern const char n0849a714[] __asm__("s_09527708");
int call0849a714(void *self, int b) __asm__("FUN_0849a714");

int call0849a714(void *self, int b)
{
    CHBTrace trace(&t0849a714);
    trace.info(m0849a714);
    M08498dcc msg(self, i0849a714);
    return send(self, lookup(self, n0849a714), b, &msg);
}

extern const CHBTraceInfo t0849b5d8 __asm__("d_09cdd934");
extern const char m0849b5d8[] __asm__("s_09527bac");
extern const CBSSMessageId i0849b5d8 __asm__("d_09527bdc");
extern const char n0849b5d8[] __asm__("s_09527be4");
int call0849b5d8(void *self, int b) __asm__("FUN_0849b5d8");

int call0849b5d8(void *self, int b)
{
    CHBTrace trace(&t0849b5d8);
    trace.info(m0849b5d8);
    M08498dcc msg(self, i0849b5d8);
    return send(self, lookup(self, n0849b5d8), b, &msg);
}

extern const CHBTraceInfo t0849b978 __asm__("d_09cdd9ac");
extern const char m0849b978[] __asm__("s_09527d0c");
extern const CBSSMessageId i0849b978 __asm__("d_09527d3c");
extern const char n0849b978[] __asm__("s_09527d44");
int call0849b978(void *self, int b) __asm__("FUN_0849b978");

int call0849b978(void *self, int b)
{
    CHBTrace trace(&t0849b978);
    trace.info(m0849b978);
    M08498dcc msg(self, i0849b978);
    return send(self, lookup(self, n0849b978), b, &msg);
}

extern const CHBTraceInfo t0849ba04 __asm__("d_09cdd9c4");
extern const char m0849ba04[] __asm__("s_09527d58");
extern const CBSSMessageId i0849ba04 __asm__("d_09527d7c");
extern const char n0849ba04[] __asm__("s_09527d84");
int call0849ba04(void *self, int b) __asm__("FUN_0849ba04");

int call0849ba04(void *self, int b)
{
    CHBTrace trace(&t0849ba04);
    trace.info(m0849ba04);
    M08498dcc msg(self, i0849ba04);
    return send(self, lookup(self, n0849ba04), b, &msg);
}

extern const CHBTraceInfo t0849ba90 __asm__("d_09cdd9dc");
extern const char m0849ba90[] __asm__("s_09527d90");
extern const CBSSMessageId i0849ba90 __asm__("d_09527db8");
extern const char n0849ba90[] __asm__("s_09527dc0");
int call0849ba90(void *self, int b) __asm__("FUN_0849ba90");

int call0849ba90(void *self, int b)
{
    CHBTrace trace(&t0849ba90);
    trace.info(m0849ba90);
    M08498dcc msg(self, i0849ba90);
    return send(self, lookup(self, n0849ba90), b, &msg);
}
