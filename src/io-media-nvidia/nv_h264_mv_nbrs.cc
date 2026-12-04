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

void mn_nbr_abc(mn_ctx *c, int x, int y, int part, int *mba, int *blka, int *suba, int *mbb, int *blkb, int *subb,
                int *mbc, int *blkc, int *subc) __asm__("FUN_081e3be0");

#define MN_GET(MB, BLK, SUB, MV, REF)                                                                    \
    if (MB < 0 || (c->s.flags[MB].flags & 0x100) || !c->s.mbs[MB].pic[list][BLK]) {                     \
        MV->v[1] = 0;                                                                                    \
        MV->v[0] = 0;                                                                                    \
        REF = -1;                                                                                        \
    } else {                                                                                             \
        mn_mb *m = &c->s.mbs[MB];                                                                        \
        MV->v[0] = m->mv[list][BLK][SUB].v[0];                                                           \
        MV->v[1] = m->mv[list][BLK][SUB].v[1];                                                           \
        REF = m->ref[list][BLK];                                                                         \
        if (c->s.cur->field && !m->field) {                                                              \
            MV->v[1] /= 2;                                                                               \
            REF *= 2;                                                                                    \
        } else if (!c->s.cur->field && c->s.mbs[MB].field) {                                             \
            MV->v[1] *= 2;                                                                               \
            REF /= 2;                                                                                    \
        }                                                                                                \
    }

void mn_mv_abc(mn_ctx *c, int x, int y, int part, int list, int *oma, int *oba, int *osa, mn_mv *mva, int *ora,
               int *omb, int *obb, int *osb, mn_mv *mvb, int *orb, int *omc, int *obc, int *osc, mn_mv *mvc,
               int *orc) __asm__("FUN_081e4f60");
void mn_mv_abc(mn_ctx *c, int x, int y, int part, int list, int *oma, int *oba, int *osa, mn_mv *mva, int *ora,
               int *omb, int *obb, int *osb, mn_mv *mvb, int *orb, int *omc, int *obc, int *osc, mn_mv *mvc,
               int *orc)
{
    int mba, blka, suba;
    int mbb, blkb, subb;
    int mbc, blkc, subc;
    int refa, refb, refc;
    mn_nbr_abc(c, x, y, part, &mba, &blka, &suba, &mbb, &blkb, &subb, &mbc, &blkc, &subc);
    MN_GET(mba, blka, suba, mva, refa)
    MN_GET(mbb, blkb, subb, mvb, refb)
    MN_GET(mbc, blkc, subc, mvc, refc)
    *oma = mba;
    *oba = blka;
    *osa = suba;
    *ora = refa;
    *omb = mbb;
    *obb = blkb;
    *osb = subb;
    *orb = refb;
    *omc = mbc;
    *obc = blkc;
    *osc = subc;
    *orc = refc;
}
