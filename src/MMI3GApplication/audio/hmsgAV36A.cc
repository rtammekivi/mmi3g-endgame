/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M36AC1Eisiiii=0x08700b78 _ZN4M36AnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock36A __asm__("d_09cf5e04");

struct M36A {
    M36A(int a, short b, int c, int d, int e, int f);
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

struct S36A {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M36A *m) __asm__("FUN_086fe934");
    void f(unsigned p) __asm__("FUN_090ee748");
    void f2(unsigned p) __asm__("FUN_090e9ac4");
    void f3(unsigned p) __asm__("FUN_090e859c");
    void f5(unsigned p) __asm__("FUN_090ca150");
    void f6(unsigned p) __asm__("FUN_090fe7a0");
    void f7(unsigned p) __asm__("FUN_090940a0");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

extern const CHBTraceInfo trace090ee748 __asm__("d_09d7f6c0");
extern const char file090ee748[] __asm__("s_099bb444");
extern const char msgA090ee748[] __asm__("s_099bb934");
extern const char msgB090ee748[] __asm__("s_099bb960");

void putv(M36A *, int) __asm__("FUN_09052b14");
int *atInt(char *list, int i) __asm__("FUN_081c8ddc");
unsigned short *atUs(char *list, int i) __asm__("FUN_080860a8");
int *atInt2(char *list, int i) __asm__("FUN_0806c590");
typedef int (*Vf)(S36A *, unsigned);

void S36A::f(unsigned p)
{
    CHBTrace trace(&trace090ee748);
    if (!sub().m_y)
        hbAssertFailed(465, file090ee748);
    char *vt = *(char **)this;
    register int v __asm__("r13") = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r12") = op0();
    int cnt = counter();
    M36A *m = new M36A(9, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(474, file090ee748);
    int t;
    if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y = sub().m_y;
        t = *(int *)(y + 104);
        const int &r = *(int *)(y + 100);
        m->put(r);
        if (lockStatus(&lock36A) == -1) {
            m->put(conv(t));
            if (lockStatus(&lock36A) == -1)
                goto ok;
        }
        goto fail;
    } else {
        trace.error(msgA090ee748, name(), p);
        goto done;
    }
ok:
    trace.info(msgB090ee748, name(), 1, conv(t));
    if (!m)
        hbAssertFailed(507, file090ee748);
    if (!send(m))
        hbAssertFailed(509, file090ee748);
    return;
fail:
    if (lockStatus(&lock36A) == -1)
        hbAssertFailed(516, file090ee748);
done:
    if (m)
        m->v1();
}

extern const CHBTraceInfo trace090e9ac4 __asm__("d_09d7f580");
extern const char file090e9ac4[] __asm__("s_099b9518");
extern const char msgA090e9ac4[] __asm__("s_099b9924");
extern const char msgB090e9ac4[] __asm__("s_099b9964");

void S36A::f2(unsigned p)
{
    CHBTrace trace(&trace090e9ac4);
    register Sub *sbp __asm__("r12") = &sub();
    __asm__("" : "+r"(sbp));
    Sub &sb = *sbp;
    if (!sb.m_y)
        hbAssertFailed(429, file090e9ac4);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    register int cnt __asm__("r10") = counter();
    M36A *m = new M36A(63, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(438, file090e9ac4);
    if (p == 0x80000000) {
        trace.info(msgA090e9ac4, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        m->putp((int *)(sb.m_y + 116));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        m->putp((int *)(sb.m_y + 120));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        m->putp((int *)(sb.m_y + 124));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        m->putp((int *)(sb.m_y + 128));
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else {
        trace.error(msgB090e9ac4, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(482, file090e9ac4);
    if (!send(m))
        hbAssertFailed(484, file090e9ac4);
    __asm__ volatile("" : : "r"(n0));
    return;
fail:
    if (lockStatus(&lock36A) == -1)
        hbAssertFailed(491, file090e9ac4);
done:
    if (m)
        m->v1();
    __asm__ volatile("" : : "r"(n0));
}

extern const CHBTraceInfo trace090e859c __asm__("d_09d7f4e0");
extern const char file090e859c[] __asm__("s_099b8af0");
extern const char msgA090e859c[] __asm__("s_099b8f8c");
extern const char msgB090e859c[] __asm__("s_099b8fcc");
extern const char msgC090e859c[] __asm__("s_099b9008");

void S36A::f3(unsigned p)
{
    CHBTrace trace(&trace090e859c);
    register Sub *sbp __asm__("r12") = &sub();
    __asm__("" : "+r"(sbp));
    Sub &sb = *sbp;
    if (!sb.m_y)
        hbAssertFailed(445, file090e859c);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    register int cnt __asm__("r10") = counter();
    M36A *m = new M36A(62, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(454, file090e859c);
    if (p == 0x80000000) {
        trace.info(msgA090e859c, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        m->putp((int *)(sb.m_y + 116));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        {
            const int &r = *(int *)(sb.m_y + 120);
            putv(m, r);
        }
        if (lockStatus(&lock36A) != -1)
            goto fail;
        m->putp((int *)(sb.m_y + 124));
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msgB090e859c, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        const int &r = *(int *)(sb.m_y + 128);
        putv(m, r);
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else {
        trace.error(msgC090e859c, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(505, file090e859c);
    if (!send(m))
        hbAssertFailed(507, file090e859c);
    __asm__ volatile("" : : "r"(n0));
    return;
fail:
    if (lockStatus(&lock36A) == -1)
        hbAssertFailed(514, file090e859c);
done:
    if (m)
        m->v1();
    __asm__ volatile("" : : "r"(n0));
}

extern const CHBTraceInfo trace090ca150 __asm__("d_09d7f120");
extern const char file090ca150[] __asm__("s_099ac0d4");
extern const char msgA090ca150[] __asm__("s_099acebc");
extern const char msgB090ca150[] __asm__("s_099acef8");
extern const char msgC090ca150[] __asm__("s_099acf30");

void S36A::f5(unsigned p0)
{
    register unsigned p __asm__("r10") = p0;
    __asm__("" : "+r"(p));
    S36A *self = this;
    CHBTrace trace(&trace090ca150);
    register Sub *sbp __asm__("r12") = &self->sub();
    __asm__("" : "+r"(sbp));
    Sub &sb = *sbp;
    if (!sb.m_y)
        hbAssertFailed(951, file090ca150);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(self, p);
    register int n0 __asm__("r13") = self->op0();
    int cnt = counter();
    M36A *m = new M36A(56, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(960, file090ca150);
    if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y = sb.m_y + 124;
        int t = *(int *)(y + 8);
        char *list = y - 24;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock36A) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            putv(m, *atInt(list, i));
            if (lockStatus(&lock36A) != -1)
                goto fail;
        }
        m->put(self->conv(t));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        trace.info(msgA090ca150, self->name(), 1, self->conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = two;
        char *y = sb.m_y + 124;
        int t = *(int *)(y + 12);
        char *list = y - 8;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock36A) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->put(*atUs(list, i));
            if (lockStatus(&lock36A) != -1)
                goto fail;
        }
        m->put(self->conv(t));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        trace.info(msgB090ca150, self->name(), 2, self->conv(t));
        goto ok;
    } else {
        trace.error(msgC090ca150, self->name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(1029, file090ca150);
    if (!self->send(m))
        hbAssertFailed(1031, file090ca150);
    return;
fail:
    if (lockStatus(&lock36A) == -1)
        hbAssertFailed(1038, file090ca150);
done:
    if (m)
        m->v1();
}

extern const CHBTraceInfo trace090fe7a0 __asm__("d_09d7f9e0");
extern const char file090fe7a0[] __asm__("s_099c1f68");
extern const char msgA090fe7a0[] __asm__("s_099c248c");
extern const char msgB090fe7a0[] __asm__("s_099c24c0");
extern const char msgC090fe7a0[] __asm__("s_099c24f8");
extern const char msgD090fe7a0[] __asm__("s_099c252c");
extern const char msgE090fe7a0[] __asm__("s_099c2568");

void S36A::f6(unsigned p)
{
    CHBTrace trace(&trace090fe7a0);
    register Sub *sbp __asm__("r12") = &sub();
    __asm__("" : "+r"(sbp));
    Sub &sb = *sbp;
    if (!sb.m_y)
        hbAssertFailed(492, file090fe7a0);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M36A *m = new M36A(19, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(501, file090fe7a0);
    if (p == 0x80000000) {
        trace.info(msgA090fe7a0, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        char *y = sb.m_y;
        int k = 136;
        m->putp((int *)(y + k));
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msgB090fe7a0, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        const int &r = *(int *)(sb.m_y + 140);
        m->put(r);
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y = sb.m_y;
        int t = *(int *)(y + 120);
        const int &r = *(int *)(y + 100);
        m->put(r);
        if (lockStatus(&lock36A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        trace.info(msgC090fe7a0, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = two;
        char *y = sb.m_y + 64;
        int t = *(int *)(y + 60);
        char *list = y + 40;
        register int n __asm__("r10") = *(int *)list;
        __asm__("" : "+r"(n));
        m->put(n);
        if (lockStatus(&lock36A) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->putp(atInt2(list, i));
            if (lockStatus(&lock36A) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        trace.info(msgD090fe7a0, name(), 2, conv(t));
        goto ok;
    } else {
        trace.error(msgE090fe7a0, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(586, file090fe7a0);
    if (!send(m))
        hbAssertFailed(588, file090fe7a0);
    return;
fail:
    if (lockStatus(&lock36A) == -1)
        hbAssertFailed(595, file090fe7a0);
done:
    if (m)
        m->v1();
}

extern const CHBTraceInfo trace090940a0 __asm__("d_09d7e720");
extern const char file090940a0[] __asm__("s_09992d0c");
extern const char msg0090940a0[] __asm__("s_099935fc");
extern const char msg1090940a0[] __asm__("s_09993634");
extern const char msg2090940a0[] __asm__("s_09993670");
extern const char msg3090940a0[] __asm__("s_099936ac");
extern const char msg4090940a0[] __asm__("s_099936e8");
extern const char msg5090940a0[] __asm__("s_0999371c");
extern const char msg6090940a0[] __asm__("s_09993760");
extern const char msg7090940a0[] __asm__("s_099937b0");
extern const char msg8090940a0[] __asm__("s_099937e8");

void S36A::f7(unsigned p)
{
    CHBTrace trace(&trace090940a0);
    register Sub *sbp __asm__("r12") = &sub();
    __asm__("" : "+r"(sbp));
    Sub &sb = *sbp;
    if (!sb.m_y)
        hbAssertFailed(628, file090940a0);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M36A *m = new M36A(4, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(637, file090940a0);
    if (p == 0x80000002) {
        trace.info(msg0090940a0, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        const int &r = *(int *)(sb.m_y + 120);
        m->put(r);
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000004) {
        trace.info(msg1090940a0, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        const int &r = *(int *)(sb.m_y + 120);
        m->put(r);
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg2090940a0, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        const int &r = *(int *)(sb.m_y + 120);
        m->put(r);
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000006) {
        trace.info(msg3090940a0, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        const int &r = *(int *)(sb.m_y + 120);
        m->put(r);
        if (lockStatus(&lock36A) != -1)
            goto fail;
        const int &r2 = *(int *)(sb.m_y + 124);
        m->put(r2);
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000000) {
        trace.info(msg4090940a0, name(), 2004);
        m->m_32 = 4;
        m->m_36 = 2004;
        const int &r = *(int *)(sb.m_y + 120);
        m->put(r);
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg5090940a0, name(), 2005);
        m->m_32 = 4;
        m->m_36 = 2005;
        const int &r = *(int *)(sb.m_y + 120);
        m->put(r);
        if (lockStatus(&lock36A) != -1)
            goto fail;
        register int k __asm__("r0") = 128;
        __asm__("" : "+r"(k));
        m->put(*(int *)(sb.m_y + k));
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000005) {
        trace.info(msg6090940a0, name(), 2006);
        m->m_32 = 4;
        m->m_36 = 2006;
        const int &r = *(int *)(sb.m_y + 120);
        m->put(r);
        if (lockStatus(&lock36A) != -1)
            goto fail;
        register int k __asm__("r0") = 128;
        __asm__("" : "+r"(k));
        m->put(*(int *)(sb.m_y + k));
        if (lockStatus(&lock36A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y = sb.m_y;
        int t = *(int *)(y + 104);
        const int &r = *(int *)(y + 100);
        putv(m, r);
        if (lockStatus(&lock36A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock36A) != -1)
            goto fail;
        trace.info(msg7090940a0, name(), 1, conv(t));
        goto ok;
    } else {
        trace.error(msg8090940a0, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(771, file090940a0);
    if (!send(m))
        hbAssertFailed(773, file090940a0);
    return;
fail:
    if (lockStatus(&lock36A) == -1)
        hbAssertFailed(780, file090940a0);
done:
    if (m)
        m->v1();
}
