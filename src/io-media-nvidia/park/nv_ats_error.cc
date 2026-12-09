/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct go_sub {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual int check();
};

struct go_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual go_sub *sub();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual void *stream();
};

struct go_base {
    virtual void v0();
    virtual void v1();
    virtual go_dvd *dvd();
};

struct go_b0 {
    virtual void w0();
    int x4;
};

extern const int go_skip_tab[] __asm__("d_082bbefc");

int go_stream_abort(void *s) __asm__("FUN_08208600");
void *go_cell_list(void *info) __asm__("FUN_08202d80");
int go_cell_skip(void *c, int dir, int n) __asm__("FUN_0826dbe0");
int go_cell_base(void *c) __asm__("FUN_0826da80");

struct go_ats : go_b0, go_base {
    char pad12[84 - 12];
    int x84;
    char pad88[92 - 88];
    int x92;
    char pad96[116 - 96];
    unsigned int x116;
    int x120;

    int Error(unsigned int r) __asm__("FUN_08214f20");
    int Seek(int lbn) __asm__("FUN_08212760");
    int NextFwd() __asm__("FUN_082133c0");
    int NextBack() __asm__("FUN_082134a0");
    void Stop() __asm__("FUN_08214bc0");
    int Flag() __asm__("FUN_08215f00");
    int Started(int r) __asm__("FUN_08211880");
};

int go_ats::Error(unsigned int r)
{
    __typeof__(&go_cell_base) pf_go_cell_base = &go_cell_base;
    int hard = 0;
    switch (r) {
    case 0x8000001d:
    case 0x80000040:
    case 0x80000041:
    case 0x80000042:
        break;
    case 0x8000004d:
        hard = 1;
        break;
    default:
        return Started(r);
    }
    go_stream_abort(dvd()->stream());
    x92 = 1;
    if (hard) {
        for (;;) {
            Stop();
            int s = dvd()->sub()->check();
            if ((unsigned int)s >> 31)
                return s;
            x120 = 1;
            int n;
            if (Flag() >= 0)
                n = NextFwd();
            else
                n = NextBack();
            if (n >= 0)
                return n;
            void *c = go_cell_list(dvd()->info());
            register __typeof__(20) k_20 __asm__("r7") = 20;
            __asm__ volatile ("" : : "r" (c));
            int k = go_cell_skip(c, Flag(), k_20);
            __asm__ volatile ("" : : "r" (k));
            if (k == 0)
                continue;
            int lbn = pf_go_cell_base(c) + k;
            __asm__ volatile ("" : : "r" (k));
            Stop();
            s = dvd()->sub()->check();
            unsigned int neg = (unsigned int)s >> 31;
            if (neg)
                return s;
            n = Seek(lbn);
            if (!((unsigned int)~n >> 31))
                continue;
            x92 = neg;
            return n;
        }
    }
    if (__builtin_expect(x84 != 0, 1)) {
        x116++;
        switch (r) {
        case 0x80000040:
            if (__builtin_expect(x116 == 0, 1))
                x116 = 1;
            break;
        case 0x80000041:
            if (x116 < 3)
                x116 = 3;
            break;
        case 0x8000001d:
        case 0x80000042:
            if (x116 < 6)
                x116 = 6;
            break;
        default:
            return Started(r);
        }
        if (x116 > 9) {
            Stop();
        } else {
            int d = go_skip_tab[x116];
            void *c = go_cell_list(dvd()->info());
            __asm__ ("" : "+r" (c));
            int k = go_cell_skip(c, Flag(), d);
            __asm__ ("" : "+r" (k));
            if (k != 0)
                return Seek(pf_go_cell_base(c) + k);
            Stop();
        }
    }
    if (Flag() >= 0)
        return NextFwd();
    return NextBack();
}
