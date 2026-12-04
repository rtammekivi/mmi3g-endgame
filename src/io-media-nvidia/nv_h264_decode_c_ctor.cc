/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__(".set _ZTV6gd_dec, 0x082bb18c\n"
        ".set _ZN6gd_ctxC1Ev, FUN_081e0600\n"
        ".global FUN_081e5de2\n.set FUN_081e5de2, _ZN6gd_decC2Ev\n"
        ".global FUN_081e5ec0\n.set FUN_081e5ec0, _ZN6gd_decC1Ev");

struct gd_ctx {
    gd_ctx();
    ~gd_ctx();
    char pad[0x538];
};

struct gd_state {
    char pad0[0x84];
    int x84;
};

struct gd_t64 {
    int lo;
    int hi;
};

struct gd_ts {
    gd_t64 t[5];
    int n;
    void Reset()
    {
        n = 0;
        gd_t64 z = {0, 0};
        t[0] = z;
        t[1] = z;
        t[2] = z;
        t[3] = z;
        t[4] = z;
    }
};

struct gd_dec {
    gd_dec();
    virtual ~gd_dec();
    int x4;
    int x8;
    gd_ctx ctx;
    int x544;
    int x548;
    int x54c[361];
    int xaf0[119];
    int xccc[775];
    int *p18e8;
    gd_state *p18ec;
    int *p18f0;
    char pad18f4[0x30];
    int x1924[16][3];
    int x19e4;
    int *x19e8;
    char pad19ec[0x1c];
    gd_ts ts;
    char pad1a34[0x1f8];
    int x1c2c;
    char pad1c30[0xc];
    int x1c3c;
    int x1c40;
    int x1c44;
    int x1c48;
    int x1c4c;
    int x1c50;
    int x1c54;
    int x1c58;
};

gd_dec::gd_dec()
{
    p18e8 = x54c;
    p18ec = (gd_state *)xaf0;
    p18f0 = xccc;
    x1c2c = 0;
    x1c3c = 0;
    x1c40 = 0;
    x1c44 = 0;
    x1c48 = 16;
    x1c58 = 0;
    for (int i = 0; i < 16; i++)
        for (int j = 0; j < 3; j++)
            x1924[i][j] = 0;
    x544 = 0;
    x19e4 = 0;
    x19e8 = 0;
    p18ec->x84 = 0;
    ts.Reset();
    x1c4c = -1;
    x1c50 = -1;
}
