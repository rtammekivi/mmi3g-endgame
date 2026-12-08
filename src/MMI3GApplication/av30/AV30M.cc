/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14C0842cf88EventC1Ei=0x0842cf88 _ZN14C0842cf88EventD1Ev=0x0842ce20 _ZN14C0842cd84EventC1Ei=0x0842cd84 _ZN14C0842cd84EventD1Ev=0x0842cd54 _ZN14C0842ccb8EventC1Ei=0x0842ccb8 _ZN14C0842ccb8EventD1Ev=0x0842cc88 _ZN14C0842cbecEventC1Ei=0x0842cbec _ZN14C0842cbecEventD1Ev=0x0842cbbc _ZN14C0842cb20EventC1Ei=0x0842cb20 _ZN14C0842cb20EventD1Ev=0x0842caf0 _ZN14C0842ca54EventC1Ei=0x0842ca54 _ZN14C0842ca54EventD1Ev=0x0842ca24 _ZN14C0842c988EventC1Ei=0x0842c988 _ZN14C0842c988EventD1Ev=0x0842c958 */
#pragma interface

class CEventBase {
public:
    CEventBase(int id, int arg);
    virtual ~CEventBase();

private:
    int m_pad[5];
};

class C0842cf88Event : public CEventBase {
public:
    C0842cf88Event(int arg);
    virtual ~C0842cf88Event();

private:
    int m_sub[10];
};

class C0842cd84Event : public CEventBase {
public:
    C0842cd84Event(int arg);
    virtual ~C0842cd84Event();

private:
    int m_sub[10];
};

class C0842ccb8Event : public CEventBase {
public:
    C0842ccb8Event(int arg);
    virtual ~C0842ccb8Event();

private:
    int m_sub[10];
};

class C0842cbecEvent : public CEventBase {
public:
    C0842cbecEvent(int arg);
    virtual ~C0842cbecEvent();

private:
    int m_sub[10];
};

class C0842cb20Event : public CEventBase {
public:
    C0842cb20Event(int arg);
    virtual ~C0842cb20Event();

private:
    int m_sub[10];
};

class C0842ca54Event : public CEventBase {
public:
    C0842ca54Event(int arg);
    virtual ~C0842ca54Event();

private:
    int m_sub[10];
};

class C0842c988Event : public CEventBase {
public:
    C0842c988Event(int arg);
    virtual ~C0842c988Event();

private:
    int m_sub[10];
};

struct T0842d708;
struct A0842d708;
class CSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(const unsigned char *a, const T0842d708 *b, A0842d708 *c);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
};

struct T0842d708 {
    short m_0;
    short m_2;
};

struct A0842d708 {
    char m_pad[16];
    int m_16;
};

struct S0842d708 {
    char m_pad[24];
    CSink *m_24;
};

int eq0842d708(char *, const unsigned char *, const T0842d708 *) __asm__("FUN_0836a740");
int h1_0842cf88(A0842d708 *, char *) __asm__("FUN_0842d6ec");
int h2_0842cf88(char *, C0842cf88Event *) __asm__("FUN_0842d344");
int h1_0842cd84(A0842d708 *, char *) __asm__("FUN_0842d6b0");
int h2_0842cd84(char *, C0842cd84Event *) __asm__("FUN_0842d310");
int h1_0842ccb8(A0842d708 *, char *) __asm__("FUN_0842d674");
int h2_0842ccb8(char *, C0842ccb8Event *) __asm__("FUN_0842d2dc");
int h1_0842cbec(A0842d708 *, char *) __asm__("FUN_0842d638");
int h2_0842cbec(char *, C0842cbecEvent *) __asm__("FUN_0842d2a8");
int h1_0842cb20(A0842d708 *, char *) __asm__("FUN_0842d5fc");
int h2_0842cb20(char *, C0842cb20Event *) __asm__("FUN_0842d274");
int h1_0842ca54(A0842d708 *, char *) __asm__("FUN_0842d5c0");
int h2_0842ca54(char *, C0842ca54Event *) __asm__("FUN_0842d240");
int h1_0842c988(A0842d708 *, char *) __asm__("FUN_0842d584");
int h2_0842c988(char *, C0842c988Event *) __asm__("FUN_0842d20c");

void f0842d708(S0842d708 *self, const unsigned char *a, const T0842d708 *b, A0842d708 *c) __asm__("FUN_0842d708");
void f0842d708(S0842d708 *self, const unsigned char *a, const T0842d708 *b, A0842d708 *c)
{
    char *m0 = (char *)self + 28;
    if (*a == *(unsigned short *)((char *)self + 44)) {
        if (eq0842d708(m0, a, b)) {
            h1_0842cf88(c, m0);
            if (self->m_24)
                self->m_24->v2();
        } else if (b->m_0 == 0 && b->m_2 == 0 && c->m_16 == 0) {
            {
                C0842cf88Event ev((int)self);
                h2_0842cf88(m0, &ev);
            }
            if (self->m_24)
                self->m_24->v2();
        }
    }
    char *m1 = (char *)self + 92;
    if (*a == *(unsigned short *)((char *)self + 108)) {
        if (eq0842d708(m1, a, b)) {
            h1_0842cd84(c, m1);
            if (self->m_24)
                self->m_24->v3();
        } else if (b->m_0 == 0 && b->m_2 == 0 && c->m_16 == 0) {
            {
                C0842cd84Event ev((int)self);
                h2_0842cd84(m1, &ev);
            }
            if (self->m_24)
                self->m_24->v3();
        }
    }
    char *m2 = (char *)self + 156;
    if (*a == *(unsigned short *)(m2 + 16)) {
        if (eq0842d708(m2, a, b)) {
            h1_0842ccb8(c, m2);
            if (self->m_24)
                self->m_24->v4();
        } else if (b->m_0 == 0 && b->m_2 == 0 && c->m_16 == 0) {
            {
                C0842ccb8Event ev((int)self);
                h2_0842ccb8(m2, &ev);
            }
            if (self->m_24)
                self->m_24->v4();
        }
    }
    char *m3 = (char *)self + 220;
    if (*a == *(unsigned short *)(m3 + 16)) {
        if (eq0842d708(m3, a, b)) {
            h1_0842cbec(c, m3);
            if (self->m_24)
                self->m_24->v5();
        } else if (b->m_0 == 0 && b->m_2 == 0 && c->m_16 == 0) {
            {
                C0842cbecEvent ev((int)self);
                h2_0842cbec(m3, &ev);
            }
            if (self->m_24)
                self->m_24->v5();
        }
    }
    char *m4 = (char *)self + 284;
    if (*a == *(unsigned short *)(m4 + 16)) {
        if (eq0842d708(m4, a, b)) {
            h1_0842cb20(c, m4);
            if (self->m_24)
                self->m_24->v6();
        } else if (b->m_0 == 0 && b->m_2 == 0 && c->m_16 == 0) {
            {
                C0842cb20Event ev((int)self);
                h2_0842cb20(m4, &ev);
            }
            if (self->m_24)
                self->m_24->v6();
        }
    }
    char *m5 = (char *)self + 348;
    if (*a == *(unsigned short *)(m5 + 16)) {
        if (eq0842d708(m5, a, b)) {
            h1_0842ca54(c, m5);
            if (self->m_24)
                self->m_24->v7();
        } else if (b->m_0 == 0 && b->m_2 == 0 && c->m_16 == 0) {
            {
                C0842ca54Event ev((int)self);
                h2_0842ca54(m5, &ev);
            }
            if (self->m_24)
                self->m_24->v7();
        }
    }
    char *m6 = (char *)self + 412;
    if (*a == *(unsigned short *)(m6 + 16)) {
        if (eq0842d708(m6, a, b)) {
            h1_0842c988(c, m6);
            if (self->m_24)
                self->m_24->v8();
        } else if (b->m_0 == 0 && b->m_2 == 0 && c->m_16 == 0) {
            {
                C0842c988Event ev((int)self);
                h2_0842c988(m6, &ev);
            }
            if (self->m_24)
                self->m_24->v8();
        }
    }
    if (*a == 0 && b->m_0 == 0 && b->m_2 == 0) {
        if (self->m_24)
            self->m_24->v12();
    }
    if (self->m_24) {
        self->m_24->v10(a, b, c);
        if ((signed char)*a == -1 && b->m_0 == 0 && b->m_2 == 0) {
            if (self->m_24)
                self->m_24->v14();
        }
    }
    __asm__ volatile("" : : "r"(b));
}
