/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"

class CHBVariant64 {
public:
    CHBVariant64(long long v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class Dms087a65e0 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int req(void *listener, const CHBString &s, int a, const void *b, int c);
};

struct Peer087a65e0;
long long peerId087a65e0(Peer087a65e0 *p) __asm__("FUN_08775bf8");

struct E087a65e0 {
    int m_0, m_4, m_8, m_12;
};

struct List087a65e0 {
    int m_count;
    E087a65e0 *at(int i) __asm__("FUN_087a6390");
};

extern const char s087a65e0a[] __asm__("s_09604188");
extern const char s087a65e0b[] __asm__("s_096041a0");
extern const char s087a65e0c[] __asm__("s_096041b0");

struct Cls087a65e0 {
    void f(int id) __asm__("FUN_087a65e0");
    char m_pad[4];
    Peer087a65e0 *m_4;
    Dms087a65e0 *m_8;
    char m_pad12[96];
    List087a65e0 m_108;
    char m_pad112[24];
    int m_136;
};

void Cls087a65e0::f(int id)
{
    Dms087a65e0 *d = m_8;
    if (d) {
        if (id == 0) {
            {
                d->req((char *)this, CHBString(s087a65e0a), 0, (const void *)id, 1);
            }
            CHBVariant64 v(peerId087a65e0(m_4));
            {
                m_8->req((char *)this, CHBString(s087a65e0b), 0, &v, 1);
            }
        } else {
            {
                d->req((char *)this, CHBString(s087a65e0c), 0, 0, 1);
            }
            List087a65e0 *l = &m_108;
            for (int i = 0; i < l->m_count;)
                l->at(i++)->m_12 = 0;
            m_136 = 0;
        }
    }
}
