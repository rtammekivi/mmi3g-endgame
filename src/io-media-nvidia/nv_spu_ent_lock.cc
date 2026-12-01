/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __movstr_i4_even=0x0804506c memset=0x08045954 */
extern "C" void *memset(void *p, int c, unsigned n);

struct gk_ent {
    unsigned char on;
    unsigned char shown;
    char pad2[10];
    unsigned int start;
    unsigned int end;
    char pad20[20];
    int id;
    char pad44[4];
    int flags;
    char pad52[0x6860 - 52];
};

struct gk_ents7 {
    gk_ent e[7];
};

struct gk_r {
    char pad0[0x24];
    int busy;
    char pad28[0x90 - 0x28];
    int dirty;
    char pad94[0x98 - 0x94];
    int m_ent;
    int m_show;
    char pada0[0x108 - 0xa0];
    gk_ent ent[8];
};

struct gk_rq {
    char pad0[0x34480];
    int wait;
    char pad34484[4];
    int pending;
    unsigned int limit;
};

void gk_msleep(int ms) __asm__("FUN_0824ba40");
void gk_mutex_lock(int m) __asm__("FUN_0824bb60");
void gk_mutex_unlock(int m) __asm__("FUN_0824bba0");
void gk_ent_hide(gk_r *r, int id) __asm__("FUN_081f1e00");

gk_ent *gk_ent_lock(gk_r *r, unsigned int ms, int w) __asm__("FUN_081efc80");
gk_ent *gk_ent_lock(gk_r *r, unsigned int ms, int w)
{
    gk_rq *q = (gk_rq *)r;

    if (!r)
        return 0;
    if (!w) {
        q->wait = 0;
        return 0;
    }
    int n;
again:
    n = 0;
    while ((q->pending || q->wait) && !r->ent[0].on && !r->busy && ms >= q->limit && n <= 499) {
        gk_msleep(1);
        n++;
    }
    if (n > 499) {
        q->wait = 0;
        return 0;
    }
    if (!r->ent[0].on)
        return 0;
    if (ms >= r->ent[0].start && ms < r->ent[0].end && r->ent[0].shown) {
        gk_mutex_lock(r->m_show);
        return &r->ent[0];
    }
    if (r->ent[0].end > ms)
        return 0;
    gk_mutex_lock(r->m_ent);
    if (r->ent[0].shown)
        gk_ent_hide(r, r->ent[0].id);
    r->ent[0].shown = 0;
    int f = r->ent[0].flags;
    *(gk_ents7 *)&r->ent[0] = *(gk_ents7 *)&r->ent[1];
    memset(&r->ent[7], 0, sizeof(gk_ent));
    r->ent[1].flags |= f;
    if (f)
        r->dirty = 1;
    gk_mutex_unlock(r->m_ent);
    goto again;
}
