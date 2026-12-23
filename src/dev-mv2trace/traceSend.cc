/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9M0804bd9cC1Ei=0x0804bd9c _ZN9M0804bd9c3addEh=0x0804bdf8 _ZN9M0804bd9cD1Ev=0x0804bdc4 _ZN9V0804e93c7reserveEi=0x0804731c _ZN9V0804e93c4dataEv=0x080471a8 */

extern char none0804a454[] __asm__("d_08051920");
void lock0804a454(void *m) __asm__("FUN_0804a378");
void unlock0804a454(void *m) __asm__("FUN_0804a390");

struct M0804bd9c {
    int m0;
    int m4;
    unsigned int m8;
    M0804bd9c(int type);
    ~M0804bd9c();
    void add(unsigned char c);
};

struct R0804e93c {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    int m;
};

struct W0804e93c {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual int f3();
    virtual void f4();
    virtual int write(const void *p, int n);
};

struct O0804e9b0 {
    void *m0;
    W0804e93c m4;
};

struct V0804e93c {
    void *m0;
    W0804e93c m4;
    void *m8;
    int m12;
    unsigned int m16;
    int m20;
    void reserve(int n);
    char *data();
    unsigned int length() const { return m16; }
    void clear()
    {
        m20 = 0;
        m16 = 0;
    }
};

struct W08049a84 {
    unsigned char m0[4];
    V0804e93c m4;
};

struct G0804a454 {
    void *m;
    G0804a454(void *x) : m(x) { lock0804a454(x); }
    ~G0804a454() { unlock0804a454(m); }
};

struct X0804a454 {
    char m0[64];
    int m64;
    int m68;
    int m72;
    int m76[2];
    int m84;
    int m88;
    char m92[0x2064 - 92];
    void *m2064;
    char m2068[20];
    V0804e93c m207c;
    int isUp() const { return m2064 != none0804a454; }
    void send(W08049a84 *w) __asm__("FUN_0804a454");
};

void X0804a454::send(W08049a84 *w)
{
    G0804a454 g(m76);
    m84++;
    if (isUp()) {
        m207c.reserve(400);
        M0804bd9c crc(0);
        for (unsigned int i = 0; i < 4; i++)
            crc.add(w->m0[i]);
        V0804e93c *s = &w->m4;
        for (unsigned int i = 0; i < s->m16; i++) {
            crc.add(s->data()[i]);
        }
        unsigned char start = 0x80;
        unsigned short c = crc.m8;
        unsigned short n = s->m16 + 4;
        unsigned char hi = n >> 8;
        unsigned char lo = n;
        unsigned char chi = c >> 8;
        unsigned char clo = c;
        V0804e93c *q = &m207c;
        W0804e93c *o = &q->m4;
        o->write(&start, 1);
        o->write(&hi, 1);
        o->write(&lo, 1);
        o->write(w, 4);
        const char *text = s->data();
        o->write(text, s->m16);
        o->write(&chi, 1);
        o->write(&clo, 1);
        unsigned int done = 0;
        while (done < m207c.m16) {
            O0804e9b0 *t = (O0804e9b0 *)m2064;
            W0804e93c *p = &t->m4;
            char *d = m207c.data();
            int k = p->write(d + done, m207c.m16 - done);
            done += k;
            if (done >= m207c.m16)
                break;
            if (k == 0)
                break;
        }
        m207c.clear();
    }
}
