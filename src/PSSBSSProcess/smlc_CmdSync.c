/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct smlc_str {
    struct dl link;
    struct wbxml_in s;
};

struct smlc_syncItem {
    struct smlc_syncItem *next;
    char pad04[0x1c - 4];
    void **data;
    struct smlc_str *src;
    struct smlc_str *tgt;
    char pad28[2];
    unsigned short status;
};

struct smlc_cmd {
    char pad00[0x30];
    struct smlc_syncItem *items;
};

struct smlc_out {
    void *link;
    char *data;
    unsigned short len;
};

struct smlc_data {
    char pad00[4];
    unsigned char type;
    char pad05[0x14 - 5];
    void *data;
    union {
        unsigned short len;
    } u;
};

struct smlc_syncData {
    int f0;
    struct smlc_data *data;
};

struct smlc_syncCtx {
    struct wbxml_arena a;
    char pad18[0x40 - sizeof(struct wbxml_arena)];
    struct smlc_syncData sync;
    char pad48[0x50 - 0x48];
    void *src;
    void *tgt;
};

void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");

int smlc_CmdSync(struct smlc_syncCtx *ctx, struct smlc_cmd *c, unsigned short status) __asm__("FUN_080c5d8c");

int smlc_CmdSync(struct smlc_syncCtx *ctx, struct smlc_cmd *c, unsigned short status)
{
    unsigned short size = 0;
    int first = 1;
    int all = 1;
    struct smlc_syncItem *it;
    struct smlc_syncData *d;
    struct smlc_data *o;
    struct smlc_out *s;

    for (it = c->items; it != 0; it = it->next) {
        if (it->status != status || (first && it->next == 0))
            all = 0;
        first = 0;
    }
    for (it = c->items; it != 0; it = it->next) {
        if (all == 0) {
            if (it->src != 0)
                size = ((it->src->s.len + 3) & ~3) + size + 12;
            if (it->tgt != 0)
                size = ((it->tgt->s.len + 3) & ~3) + size + 12;
        }
        if (it->data != 0 && *it->data != 0)
            size = ((((struct smlc_str *)*it->data)->s.len + 3) & ~3) + size + 52;
    }
    if (wbxml_ArenaGrow(&ctx->a, size) == 0)
        return 0;
    for (it = c->items; it != 0; it = it->next) {
        if (it->status != status)
            continue;
        it->status = 0;
        if (it->data != 0 && *it->data != 0) {
            d = &ctx->sync;
            o = wbxml_ArenaAlloc(&ctx->a, 52);
            d->data = o;
            o->data = wbxml_ArenaAlloc(&ctx->a, ((struct smlc_str *)*it->data)->s.len);
            bt_memcpy(d->data->data, ((struct smlc_str *)*it->data)->s.data, ((struct smlc_str *)*it->data)->s.len);
            d->data->u.len = ((struct smlc_str *)*it->data)->s.len;
            d->data->type = 3;
        }
        if (all != 1) {
            if (it->src != 0) {
                s = wbxml_ArenaAllocLink(&ctx->a, 12, &ctx->src);
                s->data = wbxml_ArenaAlloc(&ctx->a, it->src->s.len);
                s->len = it->src->s.len;
                bt_memcpy(s->data, it->src->s.data, it->src->s.len);
            }
            if (it->tgt != 0) {
                s = wbxml_ArenaAllocLink(&ctx->a, 12, &ctx->tgt);
                s->data = wbxml_ArenaAlloc(&ctx->a, it->tgt->s.len);
                s->len = it->tgt->s.len;
                bt_memcpy(s->data, it->tgt->s.data, it->tgt->s.len);
            }
        }
    }
    return 1;
}
