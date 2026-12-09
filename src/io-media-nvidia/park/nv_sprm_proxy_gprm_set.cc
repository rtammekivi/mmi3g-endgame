/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pv_sprm {
    unsigned short get(int i) __asm__("FUN_082607e0");
};

struct pv_gprm {
    unsigned short get(int i) __asm__("FUN_08266fe0");
    void set(int i, unsigned short v) __asm__("FUN_08267000");
    int counter(int i) __asm__("FUN_08267060");
};

struct pv_disc;
pv_sprm *pv_sprm_of(pv_disc *d) __asm__("FUN_08205ae0");
pv_gprm *pv_gprm_of(pv_disc *d) __asm__("FUN_08205b20");

struct pv_title {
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
    virtual pv_disc *disc();
};

struct pv_owner {
    virtual void o0();
    virtual void o1();
    virtual pv_title *title();
};

struct pv_ix {
    virtual void f0();
};

struct pv_rng {
    unsigned s[625];
    int next(unsigned short n) __asm__("FUN_08285180");
};

struct pv_proxy : pv_ix, pv_owner {
    void *owner;
    void *cur;
    int flag;
    int *res;
    pv_rng rng;

    unsigned short gprm(int i) __asm__("FUN_082667a0");
    int run(int op, int b, int c, unsigned short w, int imm, int r) __asm__("FUN_08266240");
};

int pv_proxy::run(int op, int b, int c, unsigned short w, int imm, int r)
{
    unsigned short v = w;
    if (c == 0) {
        if (imm == 0)
            v = pv_gprm_of(title()->disc())->get(r);
        else
            v = pv_sprm_of(title()->disc())->get(r);
    }
    unsigned short g = gprm(b);
    __asm__ ("" : "+r" (g));
    int res;
    switch (op) {
    case 1:
        res = v;
        break;
    case 2:
        if (c != 0)
            return 0x80000044;
        if (imm != 0)
            return 0x80000044;
        if (pv_gprm_of(title()->disc())->counter(r) == 1)
            return 0x80000044;
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        pv_gprm_of(title()->disc())->set(r, g);
        res = v;
        break;
    case 3:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        if (c == 0)
            if (imm != 0)
                return 0x80000044;
        res = g + v;
        break;
    case 4:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        if (c == 0)
            if (imm != 0)
                return 0x80000044;
        res = g - v;
        break;
    case 5:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        if (c == 0)
            if (imm != 0)
                return 0x80000044;
        res = g * v;
        break;
    case 6:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        if (c == 0)
            if (imm != 0)
                return 0x80000044;
        if (v == 0)
            return 0x80000044;
        res = g / v;
        break;
    case 7:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        if (c == 0)
            if (imm != 0)
                return 0x80000044;
        if (v == 0)
            return 0x80000044;
        res = g % v;
        break;
    case 8:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        if (c == 0)
            if (imm != 0)
                return 0x80000044;
        if (v == 0)
            return 0x80000044;
        res = rng.next(v) + 1;
        break;
    case 9:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        res = g & v;
        break;
    case 10:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        res = g | v;
        break;
    case 11:
        if (pv_gprm_of(title()->disc())->counter(b) == 1)
            return 0x80000044;
        res = g ^ v;
        break;
    default:
        return 0x80000044;
    }
    if (res > 0xffff)
        res = 0xffff;
    else if (res < 0)
        res = 0;
    pv_gprm_of(title()->disc())->set(b, res);
    return 0;
}
