/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct mb_part {
    char kind;
    char pad1[3];
    unsigned char blk[16];
    unsigned char xo[4];
    unsigned char yo[4];
};

struct sub_part {
    char kind;
    char pad1[3];
    unsigned char blk[4];
    unsigned char xo[4];
    unsigned char yo[4];
};

struct h264_mb {
    char pad0[4];
    short type;
    char field;
    char pad7[20 - 7];
    mb_part *part;
    sub_part *sub[4];
    char pad40[4];
    short left;
    short top;
    char pad48[0x1c4 - 48];
};

struct h264_slice {
    int pad0;
    int idx;
    char pad8[8];
    h264_mb *mbs;
    h264_mb *cur;
};

struct h264_ctx {
    char pad0[0x234];
    int mbaff;
    int pad238;
    h264_slice s;
};

#define BLK4(x, y) ((((y) >> 2) << 2) + ((x) >> 2))
#define SUB4(x, y) ((((x) & 4) >> 2) | (((y) & 4) >> 1))

void nv_h264_nbr_a(h264_ctx *c, int x, int y, int part, int *omb, int *oblk, int *osub) __asm__("FUN_081e4540");
void nv_h264_nbr_a(h264_ctx *c, int x, int y, int part, int *omb, int *oblk, int *osub)
{
    int blk = 0;
    int sub = 0;
    int n;
    h264_slice *s = &c->s;
    h264_mb *cur = s->cur;
    int xn;
    int xp = cur->part->xo[x];
    int yp = cur->part->yo[x];
    if (cur->type == 35 || cur->type == 36 || cur->type == 86) {
        xp += cur->sub[x]->xo[y];
        yp += cur->sub[x]->yo[y];
    }
    if (xp == 0) {
        int yn = yp;
        n = cur->left;
        if (c->mbaff && n >= 0) {
            if (s->mbs[s->idx].field == s->mbs[n].field) {
                n += s->idx & 1;
            } else if (s->mbs[s->idx].field) {
                yn *= 2;
                yn += s->idx & 1;
                if (yp > 7) {
                    yn -= 16;
                    n++;
                }
            } else {
                yn = (yp >> 1) + ((s->idx & 1) << 3);
            }
        }
        if (n >= 0) {
            blk = c->s.mbs[n].part->blk[((yn >> 2 & 3) << 2) + 3];
            if (c->s.mbs[n].part->kind == 4 || c->s.mbs[n].type == -2 || c->s.mbs[n].type == 64)
                sub = c->s.mbs[n].sub[blk]->blk[SUB4(12, yn)];
        }
    } else {
        xn = xp - 4;
        n = s->idx;
        blk = s->mbs[n].part->blk[BLK4(xn, yp)];
        if (cur->part->kind == 4 || cur->type == 64 || cur->type == -2)
            sub = c->s.mbs[n].sub[blk]->blk[SUB4(xn, yp)];
    }
    *omb = n;
    *oblk = blk;
    *osub = sub;
}

void nv_h264_nbr_b(h264_ctx *c, int x, int y, int part, int *omb, int *oblk, int *osub) __asm__("FUN_081e4760");
void nv_h264_nbr_b(h264_ctx *c, int x, int y, int part, int *omb, int *oblk, int *osub)
{
    int blk = 0;
    int sub = 0;
    int n;
    h264_slice *s = &c->s;
    h264_mb *cur = s->cur;
    int xp = cur->part->xo[x];
    int yp = cur->part->yo[x];
    if (cur->type == 35 || cur->type == 36 || cur->type == 86) {
        xp += cur->sub[x]->xo[y];
        yp += cur->sub[x]->yo[y];
    }
    if (!yp) {
        n = cur->top;
        if (c->mbaff) {
            if (s->mbs[s->idx].field) {
                if ((s->idx & 1) || (n >= 0 && !s->mbs[n].field))
                    n++;
            } else {
                n++;
                if (s->idx & 1)
                    n = s->idx - 1;
            }
        }
        if (n >= 0) {
            blk = c->s.mbs[n].part->blk[BLK4(xp, 12)];
            if (c->s.mbs[n].type == -2 || c->s.mbs[n].type == 64 || c->s.mbs[n].part->kind == 4)
                sub = c->s.mbs[n].sub[blk]->blk[SUB4(xp, 4)];
        }
    } else {
        n = s->idx;
        int yn = yp - 4;
        blk = c->s.mbs[n].part->blk[BLK4(xp, yn)];
        if (cur->type == -2 || cur->type == 64 || cur->part->kind == 4)
            sub = s->mbs[n].sub[blk]->blk[SUB4(xp, yn)];
    }
    *omb = n;
    *oblk = blk;
    *osub = sub;
}
