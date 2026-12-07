/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file083ae360[] __asm__("s_094ece74");
extern const CHBTraceInfo trace083ae360 __asm__("d_09cd9984");
extern const char textA083ae360[] __asm__("s_094ed638");
extern const char textB083ae360[] __asm__("s_094ed65c");
extern const char textA083ae478[] __asm__("s_094ed680");
extern const char textB083ae478[] __asm__("s_094ed6b0");
extern const char textC083ae478[] __asm__("s_094ed6dc");

struct B12Req {
    char m_0[12];
    int m_12;
    int m_16;
    int m_20;
    int m_24;
};

struct B12Inner {
    char m_0[124];
    char m_124[36];
    char *m_160;
};

struct B12Obj {
    char m_0[4];
    int m_4;
};

struct B12Sub {
    char m_0[40];
    B12Obj *m_40;
};

struct B12Lookup {
    char m_0[124];
    char *m_124[10];
};

struct B12Look {
    char m_0[20];
    int m_20;
    int m_24;
};

class B12Ctrl {
public:
    void f083ae478(const B12Req *req) __asm__("FUN_083ae478");
    void f083ae360(const B12Req *req) __asm__("FUN_083ae360");
    void pre083ae360(int v) __asm__("FUN_083ae0a4");

private:
    char m_0[64];
    B12Sub m_64;
};

B12Look *lookup083ae478(B12Obj *o, int v) __asm__("FUN_083ac034");
void *obj083ae478(B12Obj *o) __asm__("FUN_083ac07c");
void setA083ae478(void *o, B12Look *h, int v, int n) __asm__("FUN_08a45038");
void setB083ae478(void *o, B12Look *h, int v, int n) __asm__("FUN_08a45068");
void setC083ae478(void *o, B12Look *h, int v, int n) __asm__("FUN_08a44fbc");
B12Lookup *lookup083ae360(B12Obj *o, int v) __asm__("FUN_083ac034");
int call083ae360(int o, int a, int b) __asm__("FUN_08a0e91c");
void finish083ae360(int o, int a) __asm__("FUN_08a0e954");

void B12Ctrl::f083ae360(const B12Req *req)
{
    CHBTrace trace(&trace083ae360);
    if (m_64.m_40 == 0) {
        hbAssertFailed(2040, file083ae360);
        return;
    }
    pre083ae360(req->m_20);
    if (req->m_12 != 0) {
        trace.info(textA083ae360);
        finish083ae360(m_64.m_40->m_4, 0);
    } else {
        trace.info(textB083ae360);
        int mode = 0;
        switch (req->m_16) {
        case 0: mode = 0; break;
        case 1: mode = 1; break;
        case 2: mode = 2; break;
        case 3: mode = 3; break;
        case 4: mode = 4; break;
        case 5: mode = 5; break;
        case 6: mode = 6; break;
        case 7: mode = 7; break;
        default: mode = 0; break;
        }
        B12Lookup *l = lookup083ae360(m_64.m_40, m_64.m_40->m_4);
        if (*(int *)(*(char **)((char *)l + 160) + 128)) {
            int r = call083ae360(m_64.m_40->m_4, mode, req->m_24);
            finish083ae360(m_64.m_40->m_4, r);
        }
    }
}

void B12Ctrl::f083ae478(const B12Req *req)
{
    CHBTrace trace(&trace083ae360);
    if (m_64.m_40 == 0) {
        hbAssertFailed(1507, file083ae360);
        return;
    }
    int a = req->m_16;
    int b = req->m_20;
    trace.info(textA083ae478, a, b);
    pre083ae360(req->m_12);
    B12Look *h = lookup083ae478(m_64.m_40, m_64.m_40->m_4);
    void *o = obj083ae478(m_64.m_40);
    setA083ae478(o, h, a, 100);
    setB083ae478(o, h, b, 100);
    setC083ae478(o, h, 1, 0);
    trace.info(textB083ae478, h->m_20);
    trace.info(textC083ae478, h->m_24);
}
