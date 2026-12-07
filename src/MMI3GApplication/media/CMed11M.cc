/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct S64 {
    int w[16];
};

struct S60 {
    int w[15];
};

struct S28 {
    int w[7];
};

struct Payload08f662be {
    Payload08f662be &assign(const Payload08f662be &o) __asm__("FUN_08f662be");

    int m_w[16];
    S64 m_a;
    S60 m_b;
    S28 m_c;
};

Payload08f662be &Payload08f662be::assign(const Payload08f662be &o)
{
    if (&o != this) {
        m_w[0] = o.m_w[0];
        m_w[1] = o.m_w[1];
        m_w[2] = o.m_w[2];
        m_w[3] = o.m_w[3];
        m_w[4] = o.m_w[4];
        m_w[5] = o.m_w[5];
        m_w[6] = o.m_w[6];
        m_w[7] = o.m_w[7];
        m_w[8] = o.m_w[8];
        m_w[9] = o.m_w[9];
        m_w[10] = o.m_w[10];
        m_w[11] = o.m_w[11];
        m_w[12] = o.m_w[12];
        m_w[13] = o.m_w[13];
        m_w[14] = o.m_w[14];
        m_w[15] = o.m_w[15];
        m_a.w[0] = o.m_a.w[0];
        m_a.w[1] = o.m_a.w[1];
        m_a.w[2] = o.m_a.w[2];
        m_a.w[3] = o.m_a.w[3];
        m_a.w[4] = o.m_a.w[4];
        m_a.w[5] = o.m_a.w[5];
        m_a.w[6] = o.m_a.w[6];
        m_a.w[7] = o.m_a.w[7];
        m_a.w[8] = o.m_a.w[8];
        m_a.w[9] = o.m_a.w[9];
        m_a.w[10] = o.m_a.w[10];
        m_a.w[11] = o.m_a.w[11];
        m_a.w[12] = o.m_a.w[12];
        m_a.w[13] = o.m_a.w[13];
        int ta = o.m_a.w[14];
        int tb = o.m_a.w[15];
        m_a.w[14] = ta;
        m_a.w[15] = tb;
        m_b.w[0] = o.m_b.w[0];
        m_b.w[1] = o.m_b.w[1];
        m_b.w[2] = o.m_b.w[2];
        m_b.w[3] = o.m_b.w[3];
        m_b.w[4] = o.m_b.w[4];
        m_b.w[5] = o.m_b.w[5];
        m_b.w[6] = o.m_b.w[6];
        m_b.w[7] = o.m_b.w[7];
        m_b.w[8] = o.m_b.w[8];
        m_b.w[9] = o.m_b.w[9];
        m_b.w[10] = o.m_b.w[10];
        m_b.w[11] = o.m_b.w[11];
        m_b.w[12] = o.m_b.w[12];
        int tc = o.m_b.w[13];
        int td = o.m_b.w[14];
        m_b.w[13] = tc;
        m_b.w[14] = td;
        m_c.w[0] = o.m_c.w[0];
        m_c.w[1] = o.m_c.w[1];
        m_c.w[2] = o.m_c.w[2];
        m_c.w[3] = o.m_c.w[3];
        m_c.w[4] = o.m_c.w[4];
        m_c.w[5] = o.m_c.w[5];
        m_c.w[6] = o.m_c.w[6];
    }
    return *this;
}
