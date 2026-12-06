/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct dm_part {
    unsigned char n;
    unsigned char pad1[3];
    unsigned char map[4][4];
    unsigned char bx[4];
    unsigned char by[4];
};

struct dm_mv {
    int x;
    int y;
};

struct dm_ref {
    int pic;
    int parity;
};

struct dm_mb {
    char pad0[4];
    short type;
    char pad6[20 - 6];
    const dm_part *part;
    const dm_part *sub[4];
    char pad28[56 - 40];
    dm_mv mv0[16];
    dm_mv mv1[16];
    char pad138[0x164 - 0x138];
    int pf0[4];
    int pf1[4];
    dm_ref ref0[4];
    dm_ref ref1[4];
};

struct dm_sub {
    char pad0[24];
    dm_mb *mbs;
};

struct dm_dblk {
    char pad0[64];
    dm_sub sub;
};

static inline int dm_abs(int x)
{
    return x < 0 ? -x : x;
}

static inline int dm_sub_idx(dm_dblk *d, int m, int *pp, int x, int y)
{
    int p = d->sub.mbs[m].part->map[y][x];
    if (d->sub.mbs[m].type == -2 || d->sub.mbs[m].type == 64 || d->sub.mbs[m].part->n == 4) {
        int s = x * 4 != d->sub.mbs[m].part->bx[p];
        if (y * 4 != d->sub.mbs[m].part->by[p])
            s |= 2;
        *pp = p;
        return d->sub.mbs[m].sub[p]->map[0][s];
    }
    *pp = p;
    return 0;
}

static inline int dm_sub_idx_l(dm_dblk *d, int m, int *pp, int x, int y)
{
    int xl;
    int p = d->sub.mbs[m].part->map[y][(xl = x - 1) & 3];
    if (d->sub.mbs[m].type == -2 || d->sub.mbs[m].type == 64 || d->sub.mbs[m].part->n == 4) {
        int s = xl * 4 != d->sub.mbs[m].part->bx[p];
        if (y * 4 != d->sub.mbs[m].part->by[p])
            s |= 2;
        *pp = p;
        return d->sub.mbs[m].sub[p]->map[0][s];
    }
    *pp = p;
    return 0;
}

int dm_mv_left(dm_dblk *d, int a, int b, int x, int y, int lx, int ly) __asm__("FUN_081eaae0");
int dm_mv_left(dm_dblk *d, int a, int b, int x, int y, int lx, int ly)
{
    int pa, pb;
    int sa = dm_sub_idx(d, a, &pa, x, y);
    int sb = dm_sub_idx_l(d, b, &pb, x, y);
    int rb0, rb1, ra0, ra1;
    int b0x, b0y, a0x, a0y, b1x, b1y, a1x, a1y;
    rb0 = rb1 = ra0 = ra1 = -1;
    b0y = b1y = a0y = a1y = 0;
    b0x = b1x = a0x = a1x = 0;
    dm_mb *mb = &d->sub.mbs[b];
    if (d->sub.mbs[b].pf0[pb]) {
        rb0 = d->sub.mbs[b].ref0[pb].pic * 2 | d->sub.mbs[b].ref0[pb].parity;
        b0x = d->sub.mbs[b].mv0[pb * 4 + sb].x;
        b0y = d->sub.mbs[b].mv0[pb * 4 + sb].y;
    }
    if (d->sub.mbs[b].pf1[pb]) {
        rb1 = d->sub.mbs[b].ref1[pb].pic * 2 | d->sub.mbs[b].ref1[pb].parity;
        b1x = d->sub.mbs[b].mv1[pb * 4 + sb].x;
        b1y = d->sub.mbs[b].mv1[pb * 4 + sb].y;
    }
    dm_mb *ma = &d->sub.mbs[a];
    if (d->sub.mbs[a].pf0[pa]) {
        ra0 = d->sub.mbs[a].ref0[pa].pic * 2 | d->sub.mbs[a].ref0[pa].parity;
        a0x = d->sub.mbs[a].mv0[pa * 4 + sa].x;
        a0y = d->sub.mbs[a].mv0[pa * 4 + sa].y;
    }
    if (d->sub.mbs[a].pf1[pa]) {
        ra1 = d->sub.mbs[a].ref1[pa].pic * 2 | d->sub.mbs[a].ref1[pa].parity;
        a1x = d->sub.mbs[a].mv1[pa * 4 + sa].x;
        a1y = d->sub.mbs[a].mv1[pa * 4 + sa].y;
    }
    if ((rb0 == ra0 && dm_abs(b0x - a0x) < lx && dm_abs(b0y - a0y) < ly && rb1 == ra1
            && dm_abs(b1x - a1x) < lx && dm_abs(b1y - a1y) < ly)
        || (rb0 == ra1 && dm_abs(b0x - a1x) < lx && dm_abs(b0y - a1y) < ly && rb1 == ra0
            && dm_abs(b1x - a0x) < lx && dm_abs(b1y - a0y) < ly))
        return 0;
    return 1;
}
