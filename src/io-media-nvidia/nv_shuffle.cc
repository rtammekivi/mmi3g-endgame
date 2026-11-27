/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivsi3_i4=0x0804548c */
struct gp_threading {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual unsigned ThreadGetCurrent();
    virtual unsigned GetTimeMs();
};

gp_threading *gp_threading_get(void) __asm__("FUN_08162ee0");

struct gp_shuffle {
    unsigned seed;
    unsigned n;
    unsigned char bits[16];

    void Seed() __asm__("FUN_08217260");
    gp_shuffle &Assign(const gp_shuffle &o) __asm__("FUN_082172a0");
    unsigned Random(unsigned m) __asm__("FUN_082172c0");
    void Init(unsigned m) __asm__("FUN_08217320");
    unsigned Pick() __asm__("FUN_08217340");
    unsigned Rand() __asm__("FUN_082173e0");
    void Clear() __asm__("FUN_08217400");
    bool Test(unsigned i) __asm__("FUN_08217420");
    void Set(unsigned i) __asm__("FUN_08217440");
};

void gp_shuffle::Seed()
{
    seed = gp_threading_get()->GetTimeMs();
}

gp_shuffle &gp_shuffle::Assign(const gp_shuffle &o)
{
    *this = o;
    return *this;
}

unsigned gp_shuffle::Random(unsigned m)
{
    return (Rand() | Rand() << 15 | Rand() << 30) % m + 1;
}

void gp_shuffle::Init(unsigned m)
{
    n = m;
    Clear();
}

unsigned gp_shuffle::Pick()
{
    unsigned i = 0;
    unsigned r;
    if (n != 0) {
        do {
            if (!Test(i)) {
                do
                    r = Random(n);
                while (Test(r - 1));
                Set(r - 1);
                return r;
            }
            i++;
        } while (i < n);
    }
    Clear();
    r = Random(n);
    Set(r - 1);
    return r;
}

unsigned gp_shuffle::Rand()
{
    seed = seed * 214013 + 2531011;
    return seed >> 16 & 0x7fff;
}

void gp_shuffle::Clear()
{
    for (unsigned i = 0; i <= 12; i++)
        bits[i] = 0;
}

bool gp_shuffle::Test(unsigned i)
{
    return bits[i / 8] >> (i & 7) & 1;
}

void gp_shuffle::Set(unsigned i)
{
    unsigned char *p = &bits[i / 8];
    *p |= 1 << (i & 7);
}
