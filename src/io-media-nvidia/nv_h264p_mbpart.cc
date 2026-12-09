/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-force-mem */
struct fy_part {
    unsigned char n;
    unsigned char w;
    unsigned char h;
    unsigned char pad;
};

struct fy_mbtype {
    int x0;
    int x4;
    const fy_part *part;
};

struct fy_mbd {
    int x0;
    short type;
    char pad0[20 - 6];
    const fy_part *part;
    const fy_part *sub[4];
};

struct fy_cur {
    int x0;
    int x4;
    int x8;
    int x12;
    fy_mbd *mbd;
};

struct fy_ctx {
    char pad0[64];
    fy_cur cur;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

extern const fy_mbtype fy_p_types[] __asm__("d_082bf730");
extern const fy_mbtype fy_b_types[] __asm__("d_082bf76c");
extern const fy_part fy_part_b_direct __asm__("d_082bf61c");
extern const fy_part fy_part_16x16 __asm__("d_082bf5f8");
extern const fy_part fy_part_8x8 __asm__("d_082bf718");

void fy_mb_parts(fy_parser *p) __asm__("FUN_081d11e0");


void fy_mb_parts(fy_parser *p)
{
#define c (&p->ctx)
    fy_mbd *mb = c->cur.mbd;
    const fy_part *part;

    if (mb->type >= 32 && mb->type <= 36)
        part = fy_p_types[mb->type - 32].part;
    else {
        register short t __asm__ ("r0") = mb->type;
        if (t >= 64 && t <= 86)
            part = fy_b_types[t - 64].part;
        else if (t == -2)
            part = &fy_part_b_direct;
        else
            part = &fy_part_16x16;
    }
    mb->part = part;
    fy_mbd *m = c->cur.mbd;
    m->sub[0] = &fy_part_8x8;
    m->sub[1] = &fy_part_8x8;
    m->sub[2] = &fy_part_8x8;
    m->sub[3] = &fy_part_8x8;
}
