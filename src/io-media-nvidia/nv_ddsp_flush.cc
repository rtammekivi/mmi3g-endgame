/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern "C" void FUN_0824ba40(int n) __asm__("FUN_0824ba40");

struct hf_ddsp_ent {
    char pad[0x300];
    unsigned short *flags;
    int b;
    char *ctx;
};

struct hf_ddsp {
    int vptr;
    int busy;
    int busy2;
    char pad0[160 - 12];
    int a160;
    int a164;
    int a168;
    int a172;
    int a176;
    char pad1[0x334 - 180];
    int p334;
    int p338;
    int count;
    hf_ddsp_ent *ents;
    unsigned short *flags;
    int b;
    char *ctx;

    void flush();
    int set3(int a, int b, int c);
    void set_334(int a, int b);
    void set_4(int a, int b);
    void set_160(int a, int b);
    void nop();
};

extern "C" void hf_dec0(hf_ddsp *) __asm__("FUN_08252e60");
extern "C" void hf_dec1(hf_ddsp *) __asm__("FUN_08252f20");
extern "C" void hf_dec2a(hf_ddsp *) __asm__("FUN_08253c40");
extern "C" void hf_dec2b(hf_ddsp *) __asm__("FUN_08253500");
extern "C" void hf_dec3(hf_ddsp *, hf_ddsp_ent *) __asm__("FUN_08255960");

void hf_ddsp::flush()
{
    if (count) {
        if (busy || busy2)
            do
                FUN_0824ba40(1);
            while (busy || busy2);
        hf_ddsp_ent *e = ents;
        for (int i = 0; i < count; i++) {
            flags = e->flags;
            b = e->b;
            ctx = e->ctx;
            switch (*(int *)(ctx + 0xecc)) {
            case 0:
                hf_dec0(this);
                break;
            case 1:
                hf_dec1(this);
                break;
            case 2:
                if (*flags & 16)
                    hf_dec2a(this);
                else
                    hf_dec2b(this);
                break;
            case 3:
                hf_dec3(this, e);
                break;
            }
            e++;
        }
    }
    count = 0;
}

int hf_ddsp::set3(int a, int b, int c)
{
    a168 = a;
    a172 = b;
    a176 = c;
    return 0;
}

void hf_ddsp::set_334(int a, int b)
{
    p334 = a;
    p338 = b;
}

void hf_ddsp::set_4(int a, int b)
{
    busy = a;
    busy2 = b;
}

void hf_ddsp::set_160(int a, int b)
{
    a160 = a;
    a164 = b;
}

void hf_ddsp::nop()
{
}

extern "C" void FUN_08256840(void) __attribute__((alias("_ZN7hf_ddsp5flushEv")));
