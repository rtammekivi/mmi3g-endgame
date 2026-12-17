/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c d0971ba9c=0x0971ba9c d0971baa0=0x0971baa0 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo ti089bfdb8 __asm__("d_09d08bec");
extern const char s_089bfdb8_2[] __asm__("s_0971bbd4");
extern const char s_089bfdb8_3[] __asm__("s_0971bc14");
extern const char s_089bfdb8_1[] __asm__("s_0971bc40");
extern const char d0971ba9c[];
extern const char d0971baa0[];
extern const char s_089bfdb8_6[] __asm__("s_0971bc78");
extern const char s_089bfdb8_7[] __asm__("s_0971bcac");
extern const char s_089bfdb8_4[] __asm__("s_0971bce4");
extern const char s_089bfdb8_5[] __asm__("s_0971bd04");
extern const char s_089bfdb8_8a[] __asm__("s_0971bd34");
extern const char s_089bfdb8_8b[] __asm__("s_0971bd3c");
extern const char s_089bfdb8_8c[] __asm__("s_0971bd48");
extern const char s_089bfdb8_9[] __asm__("s_0971bd84");
extern int fn080491bc(int) __asm__("FUN_080491bc");
extern const char *fn089c2020(void *) __asm__("FUN_089c2020");
extern void fn089c24a8(void *, unsigned int) __asm__("FUN_089c24a8");

struct Sub089bfdb8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(int);
    virtual void v6();
    virtual void v7(int);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(const int &);
    virtual void v14(void *);
};

struct Base089bfdb8 {
    virtual void b0();
    char pad0[16];
};

struct C089bfdb8 : Base089bfdb8, Sub089bfdb8 {
    char pad1[0x17c - 24];
    char pad2[0x30];
    int m_1ac;
    int m_1b0;
    int m_1b4;
    int m_1b8;
    void h(char *msg) __asm__("FUN_089bfdb8");
};

void C089bfdb8::h(char *msg)
{
    CHBTrace t(&ti089bfdb8);
    switch (*(int *)(msg + 20)) {
    case 2: {
        t.warning(s_089bfdb8_2);
        char *p = (char *)this + 0x17c;
        __asm__("" : "+r"(p));
        *(int *)(p + 60) = 0;
        *(int *)(p + 52) = 0;
        register int k __asm__("r0") = 0x1b0;
        v5(*(int *)((char *)this + k));
        break;
    }
    case 3: {
        t.info(s_089bfdb8_3);
        char *p = (char *)this + 0x17c;
        *(int *)(p + 60) = 1;
        int ok = 0;
        if (*(int *)(p + 56))
            ok = 1;
        *(int *)(p + 52) = ok;
        v5(ok);
        break;
    }
    case 1: {
        t.warning(s_089bfdb8_1);
        char *p = (char *)this + 0x17c;
        __asm__("" : "+r"(p));
        *(int *)(p + 60) = 0;
        *(int *)(p + 52) = 0;
        register int k __asm__("r0") = 0x1b0;
        v5(*(int *)((char *)this + k));
        break;
    }
    case 6: {
        t.info(s_089bfdb8_6, m_1ac ? d0971ba9c : d0971baa0);
        v13(1);
        m_1ac = 0;
        break;
    }
    case 7: {
        if (t.isEnabled(64)) {
            char *q = msg + 20;
            __asm__("" : "+r"(q));
            int r = fn080491bc(*(int *)(q + 20));
            t.debug(s_089bfdb8_7, m_1ac ? d0971ba9c : d0971baa0, *(int *)(q + 20), r);
        }
        v13(0);
        m_1ac = 0;
        break;
    }
    case 4: {
        if (t.isEnabled(64))
            t.debug(s_089bfdb8_4, fn089c2020(msg + 24));
        v14(msg + 24);
        break;
    }
    case 5: {
        if (t.isEnabled(64)) {
            char *q = msg + 20;
            __asm__("" : "+r"(q));
            int r = fn080491bc(*(int *)(q + 20));
            t.debug(s_089bfdb8_5, *(int *)(q + 20), r);
        }
        fn089c24a8((Sub089bfdb8 *)this, 0x80000003);
        break;
    }
    case 8: {
        if (t.isEnabled(64)) {
            char *q = msg + 20;
            __asm__("" : "+r"(q));
            const char *s = *(int *)(q + 8) ? s_089bfdb8_8a : s_089bfdb8_8b;
            t.debug(s_089bfdb8_8c, s, *(int *)(q + 12), *(int *)(q + 16));
        }
        v7(*(int *)(msg + 28));
        break;
    }
    case 9: {
        if (t.isEnabled(64)) {
            char *q = msg + 20;
            __asm__("" : "+r"(q));
            int r = fn080491bc(*(int *)(q + 20));
            t.debug(s_089bfdb8_9, *(int *)(q + 20), r);
        }
        fn089c24a8((Sub089bfdb8 *)this, 0xc0000003);
        char *p = (char *)this + 0x17c;
        __asm__("" : "+r"(p));
        *(int *)(p + 60) = 0;
        *(int *)(p + 52) = 0;
        register int k __asm__("r0") = 0x1b0;
        v5(*(int *)((char *)this + k));
        break;
    }
    }
}
