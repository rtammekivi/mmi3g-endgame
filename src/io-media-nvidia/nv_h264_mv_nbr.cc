/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct mn_mv {
    int v[2];
};

struct mn_mb {
    char pad0[6];
    char field;
    char pad7[56 - 7];
    mn_mv mv[2][4][4];
    char pad138[0x144 - 0x138];
    int ref[2][4];
    void *pic[2][4];
    char pad184[0x1c4 - 0x184];
};

struct mn_mbflags {
    unsigned short flags;
    char pad[8];
};

struct mn_slice {
    char pad0[8];
    mn_mbflags *flags;
    char pad12[4];
    mn_mb *mbs;
    mn_mb *cur;
};

struct mn_ctx {
    char pad0[0x23c];
    mn_slice s;
};

void mn_nbr_a(mn_ctx *c, int x, int y, int part, int *mb, int *blk, int *sub) __asm__("FUN_081e4540");
void mn_nbr_b(mn_ctx *c, int x, int y, int part, int *mb, int *blk, int *sub) __asm__("FUN_081e4760");
void mn_nbr_c(mn_ctx *c, int x, int y, int part, int *mb, int *blk, int *sub) __asm__("FUN_081e4900");

#define MN_FN(name, nbr)                                                                                         \
    void name(mn_ctx *c, int x, int y, int part, int list, int *omb, int *oblk, int *osub, mn_mv *mv, int *oref) \
    {                                                                                                            \
        int mb;                                                                                                  \
        int blk;                                                                                                 \
        int sub;                                                                                                 \
        int ref;                                                                                                 \
        nbr(c, x, y, part, &mb, &blk, &sub);                                                                     \
        if (mb < 0 || (c->s.flags[mb].flags & 0x100) || !c->s.mbs[mb].pic[list][blk]) {                          \
            mv->v[1] = 0;                                                                                        \
            mv->v[0] = 0;                                                                                        \
            ref = -1;                                                                                            \
        } else {                                                                                                 \
            mn_mb *m = &c->s.mbs[mb];                                                                            \
            mv->v[0] = m->mv[list][blk][sub].v[0];                                                               \
            mv->v[1] = m->mv[list][blk][sub].v[1];                                                               \
            ref = m->ref[list][blk];                                                                             \
            if (c->s.cur->field && !m->field) {                                                                  \
                mv->v[1] /= 2;                                                                                   \
                ref *= 2;                                                                                        \
            } else if (!c->s.cur->field && c->s.mbs[mb].field) {                                                 \
                mv->v[1] *= 2;                                                                                   \
                ref /= 2;                                                                                        \
            }                                                                                                    \
        }                                                                                                        \
        *omb = mb;                                                                                               \
        *oblk = blk;                                                                                             \
        *osub = sub;                                                                                             \
        *oref = ref;                                                                                             \
    }

void mn_mv_a(mn_ctx *c, int x, int y, int part, int list, int *omb, int *oblk, int *osub, mn_mv *mv, int *oref)
    __asm__("FUN_081e5380");
void mn_mv_b(mn_ctx *c, int x, int y, int part, int list, int *omb, int *oblk, int *osub, mn_mv *mv, int *oref)
    __asm__("FUN_081e54c0");
void mn_mv_c(mn_ctx *c, int x, int y, int part, int list, int *omb, int *oblk, int *osub, mn_mv *mv, int *oref)
    __asm__("FUN_081e5600");

MN_FN(mn_mv_a, mn_nbr_a)
MN_FN(mn_mv_b, mn_nbr_b)
MN_FN(mn_mv_c, mn_nbr_c)
