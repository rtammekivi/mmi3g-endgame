/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class L087a121c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void v2();
    virtual void v3(signed char *p, short *q, char *r);
    virtual void vf4();
    virtual void v5();
    virtual void vf6();
    virtual void v7();
};

int cmp087a121c(char *k, signed char *p, short *q) __asm__("FUN_0836a740");
int cp087a121c(char *r, char *k) __asm__("FUN_087a11d0");
void mk087a121c(char *tmp, char *self) __asm__("FUN_087a0f9c");
char *as087a121c(char *k, char *tmp) __asm__("FUN_087a11ec");
void ds087a121c(char *tmp) __asm__("FUN_087a0ffc");

struct C087a121c {
    void f(signed char *p, short *q, char *r) __asm__("FUN_087a121c");
    char m_pad[24];
    L087a121c *m_24;
};

void C087a121c::f(signed char *p, short *q, char *r)
{
    char *self = (char *)this;
    char *sub = self + 28;
    char tmp[28];
    if ((unsigned char)*p == *(unsigned short *)(self + 44)) {
        if (cmp087a121c(sub, p, q)) {
            cp087a121c(r, sub);
            if (m_24)
                m_24->v2();
        } else if (q[0] == 0 && q[1] == 0 && *(int *)(r + 16) == 0) {
            mk087a121c(tmp, self);
            as087a121c(sub, tmp);
            ds087a121c(tmp);
            if (m_24)
                m_24->v2();
        }
    }
    if (*p == 0 && q[0] == 0 && q[1] == 0) {
        if (m_24)
            m_24->v5();
    }
    if (m_24)
        m_24->v3(p, q, r);
    if (*p == -1 && q[0] == 0 && q[1] == 0) {
        if (m_24)
            m_24->v7();
    }
    __asm__ volatile("" : : "r"(q));
}
