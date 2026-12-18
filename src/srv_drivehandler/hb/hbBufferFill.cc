/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9V0804e93c7reserveEib=0x080544bc _ZN9V0804e93c4fillEP9V0804ea10i=0x08054584 */

struct V0804ea10 {
    virtual ~V0804ea10();
    virtual int p2(int ms) = 0;
    virtual void p3() = 0;
    virtual void p4();
    virtual int p5(void *buf, int n) = 0;
};

unsigned int refs08047090(void *p) __asm__("FUN_08054114");

struct R08046f58 {
    void *p;
    unsigned int refs() const { return refs08047090(p); }
};

struct D08047090 {
    void *vt;
    int ref;
    char data[1];
};

struct V0804e93c {
    void *vt0;
    void *vt4;
    R08046f58 m8;
    int m12;
    int m16;
    int m20;
    void reserve(int size, bool unique);
    void fill(V0804ea10 *src, int n);
};

void V0804e93c::fill(V0804ea10 *src, int n)
{
    reserve(m16 + n, m8.refs() > 1);
    D08047090 *d = (D08047090 *)m8.p;
    if (d) {
        if (n) {
            char *at = d->data + m16;
            m16 += src->p5(at, n);
        }
    }
}
