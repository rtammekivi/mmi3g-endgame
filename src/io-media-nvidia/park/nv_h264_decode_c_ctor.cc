/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const char gd_decode_c_vt[] __asm__("d_082bb18c");

struct gd_dbk {
    char pad[0x84];
    int x84;
};

struct gd_cnt {
    long long v[5];
    int n;
};

struct gd_st {
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int x18;
    int g;
    void reset()
    {
        e = -1;
        f = -1;
    }
};

struct gd_decode_c {
    gd_decode_c();
    const void *vt;
    int x4;
    int x8;
    char m[0x544 - 12];
    int x544;
    int x548;
    char bufa[0xaf0 - 0x54c];
    gd_dbk bufb;
    char padb[0xccc - 0xaf0 - sizeof(gd_dbk)];
    char bufc[0x18e8 - 0xccc];
    char *pa;
    gd_dbk *pb;
    char *pc;
    char pad18f4[0x1924 - 0x18f4];
    int z[16][3];
    char pad19e4[0x19e4 - 0x19e4];
    int x19e4;
    void *x19e8;
    char pad19ec[0x1a08 - 0x19ec];
    gd_cnt cnt;
    char pad1a34[0x1c2c - 0x1a34];
    int x1c2c;
    char pad1c30[0x1c3c - 0x1c30];
    gd_st st;
};

void gd_member_ctor(void *m) __asm__("FUN_081e0600");

gd_decode_c::gd_decode_c()
{
    vt = gd_decode_c_vt + 8;
    gd_member_ctor(m);
    pa = bufa;
    pb = &bufb;
    pc = bufc;
    x1c2c = 0;
    st.a = 0;
    st.b = 0;
    st.c = 0;
    st.d = 16;
    st.g = 0;
    for (int i = 0; i < 16; i++)
        for (int j = 0; j < 3; j++)
            z[i][j] = 0;
    x544 = 0;
    x19e4 = 0;
    x19e8 = 0;
    pb->x84 = 0;
    gd_cnt *c = &cnt;
    c->n = 0;
    c->v[0] = 0;
    c->v[1] = 0;
    c->v[2] = 0;
    c->v[3] = 0;
    c->v[4] = 0;
    st.reset();
}

__asm__(".global FUN_081e5ec0\n.set FUN_081e5ec0, _ZN11gd_decode_cC1Ev");
