/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
typedef unsigned int size_t;
extern "C" void *memset(void *s, int c, size_t n);

struct fz_smb {
    char pad0[8];
    int x8;
    char pad1[55 - 12];
    unsigned char nz8[8];
    unsigned char nz16[16];
};

struct fz_sctx {
    char pad0[0x4b28];
    int x4b28;
    char pad1[0x4efc - 0x4b28 - 4];
    fz_smb *mb;
    char pad2[0x4f20 - 0x4efc - 4];
    int x4f20;
    char pad3[0x4fb4 - 0x4f20 - 4];
    int x4fb4;
    char pad4[0x6c70 - 0x4fb4 - 4];
    int x6c70;
};

struct fz_sparser {
    char pad0[68];
    fz_sctx ctx;

    void StartMb(int x) __asm__("FUN_081d7840");
    void InitMbFrame() __asm__("FUN_081d78e0");
    void InitMbField() __asm__("FUN_081d7a00");
};

void fz_sparser::StartMb(int x)
{
    fz_sctx *c = &ctx;
    c->x4b28 = c->x4f20;
    if (c->x6c70)
        InitMbField();
    else
        InitMbFrame();
    __asm__ volatile ("" : : "r" (x));
    fz_smb *m = c->mb;
    m->x8 = x;
    memset(c->mb->nz16, 0, 16);
    memset(c->mb->nz8, 0, 8);
    c->x4fb4 = 0;
}
