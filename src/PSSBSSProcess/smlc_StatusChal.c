/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"
#include "wbxml.h"

struct smlc_status {
    char pad00[0x28];
    struct wbxml_in data;
    struct smlc_item *items;
};

struct smlc_str2 {
    struct wbxml_in name;
    struct wbxml_in value;
};

struct smlc_meta {
    struct smlc_str2 *type;
    char pad04[0x24 - 0x04];
    struct wbxml_in anchor;
    char pad2c[0x3c - 0x2c];
    char *format;
};

struct smlc_loc {
    char pad00[8];
    struct wbxml_in uri;
};

struct smlc_item {
    struct smlc_item *next;
    char pad04[0x1c - 0x04];
    struct smlc_meta *meta;
    struct smlc_loc *src;
    struct smlc_loc *tgt;
    char pad28[0x2a - 0x28];
    unsigned short status;
};

struct smlc_target {
    struct dl link;
    const char *uri;
    char *name;
    char pad10[0x18 - 0x10];
    const char *type;
    unsigned char status;
    char pad1d[0x4f - 0x1d];
    char last[0x88 - 0x4f];
    unsigned int anchor;
    char *nameBuf;
};

struct smlc_cbs {
    char pad00[9];
    unsigned char mode;
};

struct smlc_g {
    unsigned int flags;
    unsigned char mode;
    unsigned char state;
    char pad006[0x0d - 0x06];
    unsigned char phase;
    char pad00e[0x2c - 0x0e];
    unsigned short pending;
    char pad02e[0x38 - 0x2e];
    struct smlc_item *item;
    char pad03c[0x17c - 0x3c];
    struct smlc_cbs *cb;
    char pad180[0x1b0 - 0x180];
    union {
        struct {
            char pad00[8];
            char *tgt;
            char *src;
            char *format;
        } t;
    } ev;
    char pad1c4[0x628 - 0x1c4];
    struct smlc_target *target;
};

extern struct smlc_g smlc __asm__("d_083d4550");

int wbxml_StrToUInt(struct wbxml_in *s) __asm__("FUN_080da1ac");
unsigned char wbxml_StrCmp(struct wbxml_in *s, const char *b) __asm__("FUN_080da1f4");
struct smlc_target *smlc_FindTarget(struct wbxml_in *uri) __asm__("FUN_080c6094");
void smlc_Notify(unsigned char type, unsigned short arg) __asm__("FUN_080c4350");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");

int smlc_StatusChal(struct smlc_status *s) __asm__("FUN_080c60d4");

int smlc_StatusChal(struct smlc_status *s)
{
    unsigned short code;
    unsigned short st;
    unsigned short n;

    if (smlc.phase == 0) {
        smlc.phase++;
        smlc.item = s->items;
    }
    code = wbxml_StrToUInt(&s->data);
    while (smlc.item != 0) {
        if (smlc.phase == 1) {
            smlc.phase++;
            smlc.target = 0;
            smlc.item->status = 200;
            if (smlc.state <= 5) {
                if (smlc.item->tgt != 0 && smlc.item->tgt->uri.len != 0)
                    smlc.target = smlc_FindTarget(&smlc.item->tgt->uri);
                if (smlc.target == 0) {
                    if (smlc.state <= 3) {
                        smlc.ev.t.tgt = 0;
                        smlc.ev.t.src = 0;
                        smlc.ev.t.format = 0;
                        if (smlc.item->tgt != 0)
                            smlc.ev.t.tgt = smlc.item->tgt->uri.data;
                        if (smlc.item->src != 0)
                            smlc.ev.t.src = smlc.item->src->uri.data;
                        if (smlc.item->meta != 0)
                            smlc.ev.t.format = smlc.item->meta->format;
                        smlc_Notify(9, 200);
                        if (smlc.flags & 8)
                            return 2;
                    } else
                        smlc.item->status = 404;
                } else {
                    if (smlc.item->meta != 0 && smlc.item->meta->anchor.len != 0)
                        smlc.target->anchor = wbxml_StrToUInt(&smlc.item->meta->anchor);
                    if (smlc.cb->mode == 2) {
                        st = code;
                        if (code != 225)
                            smlc.target->status = code + 56;
                        switch (st) {
                        case 200:
                        case 202:
                        case 204:
                        case 206:
                            st = 200;
                        case 207:
                        case 209:
                        case 225:
                            if (smlc.item->meta == 0 || smlc.item->meta->type == 0
                                || smlc.item->meta->type->name.len == 0 || smlc.target->type == 0
                                || wbxml_StrCmp(&smlc.item->meta->type->name, smlc.target->type) != 0) {
                                if (smlc.item->status == 200) {
                                    smlc.item->status = 508;
                                    if (st != 206)
                                        smlc.target->status = st + 57;
                                }
                            }
                            break;
                        }
                        if (smlc.item->meta != 0 && smlc.item->meta->type != 0)
                            bt_memcpy(smlc.target->last, smlc.item->meta->type->value.data,
                                      smlc.item->meta->type->value.len);
                    }
                }
            } else
                smlc.item->status = 400;
        }
        if (smlc.phase == 2) {
            if (smlc.target != 0 && (smlc.target->name == 0 || *smlc.target->name == 0) && smlc.item->src != 0
                && smlc.item->src->uri.len != 0) {
                n = bt_os_strlen(smlc.item->src->uri.data) + 1;
                if ((smlc.target->nameBuf = internStarRec_PAL_malloc(n)) == 0)
                    return 2;
                bt_memcpy(smlc.target->nameBuf, smlc.item->src->uri.data, n);
                smlc.target->name = smlc.target->nameBuf;
            }
            smlc.phase++;
        }
        if (smlc.phase == 3) {
            smlc.phase = 1;
            smlc.item = smlc.item->next;
        }
    }
    smlc.pending = 1;
    return 0;
}
