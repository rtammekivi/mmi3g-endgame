/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */

extern "C" void *memset(void *, int, unsigned int) throw();

struct gb_fs {
    int flags;
    int ref_t;
    int ref_b;
    int x12;
    int x16;
    int x20;
    int out_t;
    int out_b;
    char pad32[88 - 32];
};

struct gb_tri {
    int a;
    int b;
    int c;
    gb_tri() : a(0), b(0), c(0) {}
    ~gb_tri();
};

struct gb_dpb {
    gb_dpb();
    int SetSink(int s) __asm__("FUN_081ddfa0");
    int Reset() throw() __asm__("FUN_081ddfc0");
    int Flush() __asm__("FUN_081de000");
    int SetCount(unsigned int n) __asm__("FUN_081de0c0");
    int SetA(int v) __asm__("FUN_081de0e0");
    int SetBC(long long bc) __asm__("FUN_081de100");
    int Empty() __asm__("FUN_081dfa20");
    void Bump() __asm__("FUN_081dfa60");

    void *const *vt;
    int sink;
    char pad8[0x1048 - 8];
    int hc;
    int count;
    gb_fs fs[17];
    gb_fs *cur;
    int x162c;
    int out_idx;
    char pad1634[0x163c - 0x1634];
    gb_tri tri;
    char pad1648[0x1664 - 0x1648];
};

int gb_dpb::Flush()
{
    int i;
    for (i = 0; i < count; i++) {
        fs[i].out_t = 0;
        fs[i].out_b = 0;
    }
    for (i = 0; i < count; i++) {
        if ((!(fs[i].flags & 1) || (!fs[i].ref_t && !fs[i].out_t)) && (!(fs[i].flags & 2) || (!fs[i].ref_b && !fs[i].out_b)))
            fs[i].flags = 0;
    }
    while (!Empty())
        Bump();
    return 0;
}

int gb_dpb::SetCount(unsigned int n)
{
    if (n > 17)
        return 0x8000000a;
    count = n;
    return 0;
}

int gb_dpb::SetA(int v)
{
    tri.a = v;
    return 0;
}

int gb_dpb::SetBC(long long bc)
{
    *(long long *)&tri.b = bc;
    return 0;
}
