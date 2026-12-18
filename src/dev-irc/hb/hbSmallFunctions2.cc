/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9M08050d1cD1Ev=0x0806cd2c _ZN9X08050d1cD1Ev=0x0806cd50 */

struct M08050d1c {
    ~M08050d1c();
    int m_d[6];
};
struct X08050d1c {
    ~X08050d1c();
    int m_0;
    M08050d1c m_4;
    int m_28;
};
X08050d1c::~X08050d1c()
{
    m_28 = 0;
}

struct I08050f64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct P08050f64 {
    int m_0;
    int m_4;
    I08050f64 *m_8;
};
void f08050f64(P08050f64 *p) __asm__("FUN_08068c04");
void f08050f64(P08050f64 *p)
{
    if (p->m_8)
        p->m_8->v2();
}
