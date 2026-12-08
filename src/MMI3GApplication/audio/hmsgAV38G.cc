/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38GC1Eisiiii=0x08700b78 _ZN4M38GnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38G __asm__("d_09cf5e04");

struct M38G {
    M38G(int a, short b, int c, int d, int e, int f);
    void *operator new(unsigned size) throw();
    virtual void v0();
    virtual void v1();
    void put(int v) __asm__("FUN_08700a80");
    void putp(int *v) __asm__("FUN_08700aa8");
    char m_pad[28];
    int m_32;
    short m_36;
    char m_tail[42];
};

struct S38G {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38G *m) __asm__("FUN_086fe934");
    void f09091e58(unsigned p) __asm__("FUN_09091e58");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38G *, unsigned);
char *at080860a8(char *, int) __asm__("FUN_080860a8");
char *at087dfa9c(char *, int) __asm__("FUN_087dfa9c");
char *at087e03a8(char *, int) __asm__("FUN_087e03a8");
void h09052b14int(M38G *, int) __asm__("FUN_09052b14");
void h09090f6cchar(M38G *, char *) __asm__("FUN_09090f6c");
void h09090f6cint(M38G *, int *) __asm__("FUN_09090f6c");
void h090910e4int(M38G *, int *) __asm__("FUN_090910e4");
void h09091178char(M38G *, char *) __asm__("FUN_09091178");
void h0909121cint(M38G *, int *) __asm__("FUN_0909121c");
void h09091c18int(M38G *, int *) __asm__("FUN_09091c18");
extern const CHBTraceInfo trace09091e58 __asm__("d_09d7e680");
extern const char file09091e58[] __asm__("s_09991830");
extern const char msg09091e58_0[] __asm__("s_099924c0");
extern const char msg09091e58_1[] __asm__("s_099924fc");
extern const char msg09091e58_2[] __asm__("s_09992540");
extern const char msg09091e58_3[] __asm__("s_09992580");
extern const char msg09091e58_4[] __asm__("s_099925bc");
extern const char msg09091e58_5[] __asm__("s_099925f8");
extern const char msg09091e58_6[] __asm__("s_09992634");
extern const char msg09091e58_7[] __asm__("s_0999266c");
extern const char msg09091e58_8[] __asm__("s_099926a4");
extern const char msg09091e58_9[] __asm__("s_099926dc");
extern const char msg09091e58_10[] __asm__("s_09992718");
extern const char msg09091e58_11[] __asm__("s_0999274c");
extern const char msg09091e58_12[] __asm__("s_09992784");
extern const char msg09091e58_13[] __asm__("s_099927c0");
extern const char msg09091e58_14[] __asm__("s_099927fc");
extern const char msg09091e58_15[] __asm__("s_09992834");
extern const char msg09091e58_16[] __asm__("s_09992864");
extern const char msg09091e58_17[] __asm__("s_099928a4");
extern const char msg09091e58_18[] __asm__("s_099928d8");

void S38G::f09091e58(unsigned p)
{
    CHBTrace trace(&trace09091e58);
    if (!sub().m_y)
        hbAssertFailed(1591, file09091e58);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38G *m = new M38G(3, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(1600, file09091e58);
    if (p == 0x80000003) {
        trace.info(msg09091e58_0, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 396;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38G) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000004) {
        trace.info(msg09091e58_1, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        {
            int k = 400;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38G) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000000) {
        trace.info(msg09091e58_2, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        {
            int k = 404;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38G) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg09091e58_3, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        {
            int k = 408;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38G) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000002) {
        trace.info(msg09091e58_4, name(), 2004);
        m->m_32 = 4;
        m->m_36 = 2004;
        {
            int k = 412;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38G) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y0 = sub().m_y;
        int k = 324;
        int t = *(int *)(y0 + k);
        h09090f6cint(m, (int *)(y0 + 100));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_5, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y0 = sub().m_y;
        int k = 332;
        int t = *(int *)(y0 + k);
        char *list = y0 + 116;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38G) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h09090f6cchar(m, at087e03a8(list, i));
            if (lockStatus(&lock38G) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_6, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000008) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int k = 356;
        int t = *(int *)(y0 + k);
        char *list = y0 + 144;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38G) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->put(*(unsigned short *)at080860a8(list, i));
            if (lockStatus(&lock38G) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_7, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000009) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 360;
        int t = *(int *)(y0 + k);
        char *list = y0 + 160;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38G) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->put(*(unsigned short *)at080860a8(list, i));
            if (lockStatus(&lock38G) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_8, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int k = 348;
        int t = *(int *)(y0 + k);
        char *list = y0 + 176;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38G) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h09091178char(m, at087dfa9c(list, i));
            if (lockStatus(&lock38G) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_9, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000007) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 352;
        int t = *(int *)(y0 + k);
        h090910e4int(m, (int *)(y0 + 208));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_10, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 7;
        char *y0 = sub().m_y;
        int k = 328;
        int t = *(int *)(y0 + k);
        int k0 = 216;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_11, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 8;
        char *y0 = sub().m_y;
        int k = 336;
        int t = *(int *)(y0 + k);
        {
            int k = 220;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_12, name(), 8, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 9;
        char *y0 = sub().m_y;
        int k = 340;
        int t = *(int *)(y0 + k);
        {
            int k = 224;
            m->put(*(unsigned short *)(y0 + k));
        }
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_13, name(), 9, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 10;
        char *y0 = sub().m_y;
        int k = 344;
        int t = *(int *)(y0 + k);
        {
            int k = 228;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_14, name(), 10, conv(t));
        goto ok;
    } else if (p == 0xc000000a) {
        m->m_32 = 2;
        m->m_36 = 12;
        char *y0 = sub().m_y;
        int k = 364;
        int t = *(int *)(y0 + k);
        {
            int k = 232;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_15, name(), 12, conv(t));
        goto ok;
    } else if (p == 0xc000000b) {
        m->m_32 = 2;
        m->m_36 = 11;
        char *y0 = sub().m_y;
        int k = 368;
        int t = *(int *)(y0 + k);
        h0909121cint(m, (int *)(y0 + 236));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_16, name(), 11, conv(t));
        goto ok;
    } else if (p == 0xc000000c) {
        m->m_32 = 2;
        m->m_36 = 13;
        char *y0 = sub().m_y;
        int k = 372;
        int t = *(int *)(y0 + k);
        h09091c18int(m, (int *)(y0 + 264));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38G) != -1)
            goto fail;
        trace.info(msg09091e58_17, name(), 13, conv(t));
        goto ok;
    } else {
        trace.error(msg09091e58_18, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(1927, file09091e58);
    if (!send(m))
        hbAssertFailed(1929, file09091e58);
    return;
fail:
    if (lockStatus(&lock38G) == -1)
        hbAssertFailed(1936, file09091e58);
done:
    if (m)
        m->v1();
}
