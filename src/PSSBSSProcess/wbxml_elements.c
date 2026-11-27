/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

extern char wbxml_gt4228[] __asm__("s_082e4228");
extern char wbxml_gt41c8[] __asm__("d_082e41c8");
extern char wbxml_gt4168[] __asm__("d_082e4168");
extern char wbxml_gt40fc[] __asm__("d_082e40fc");
extern char wbxml_gt4048[] __asm__("d_082e4048");
extern char wbxml_gt3fc4[] __asm__("d_082e3fc4");
extern char wbxml_gt3ef8[] __asm__("d_082e3ef8");
extern char wbxml_gt3e98[] __asm__("d_082e3e98");
extern char wbxml_gt3d84[] __asm__("d_082e3d84");
extern char wbxml_gt3d6c[] __asm__("d_082e3d6c");
extern char wbxml_gt3b8c[] __asm__("d_082e3b8c");
extern char wbxml_tbl55[] __asm__("d_082e3b50");

struct el60 {
    char pad00[20];
    unsigned char kind;
    unsigned char flags;
    char pad16[2];
    unsigned char flags2;
    char pad19[3];
    struct wbxml_in a;
    void *child;
    struct wbxml_in b;
    void *list;
};

void wbxml_El25(struct el60 *p) __asm__("FUN_080c8050");
void wbxml_El25(struct el60 *p)
{
    void *q;

    switch (wbxml_g.cur->level) {
    case 2:
        wbxml_Concat(&p->a);
        break;
    case 27:
        p->child = q = wbxml_Alloc(24);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMetInf, q);
        break;
    case 1:
        wbxml_Concat(&p->b);
        break;
    case 12:
        q = wbxml_AllocLink(52, &p->list);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElItem, q);
        break;
    case 31:
        p->flags2 |= 1;
        break;
    case 25:
        p->flags |= 2;
        wbxml_Suspend();
        break;
    }
}

struct el52 {
    char pad00[20];
    unsigned char kind;
    unsigned char flags;
    char pad16[2];
    unsigned char flags2;
    char pad19[3];
    struct wbxml_in a;
    void *meta;
    void *list;
    void *cred;
};

void wbxml_El22(struct el52 *p) __asm__("FUN_080c8124");
void wbxml_El22(struct el52 *p)
{
    void *q;

    switch (wbxml_g.cur->level) {
    case 2:
        wbxml_Concat(&p->a);
        break;
    case 27:
        p->meta = q = wbxml_Alloc(24);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMetInf, q);
        break;
    case 12:
        q = wbxml_AllocLink(52, &p->list);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElItem, q);
        break;
    case 9:
        p->cred = q = wbxml_Alloc(76);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMeta, q);
        break;
    case 31:
        p->flags2 |= 1;
        break;
    case 38:
        p->flags2 |= 4;
        break;
    case 22:
    case 23:
    case 24:
    case 42:
        p->flags |= 2;
        wbxml_Suspend();
        break;
    }
}

struct el56 {
    char pad00[20];
    unsigned char kind;
    unsigned char flags;
    char pad16[2];
    unsigned char flags2;
    char pad19[3];
    struct wbxml_in a;
    void *meta;
    void *list;
    struct wbxml_in b;
    void *cred;
};

void wbxml_El28(struct el56 *p) __asm__("FUN_080c8228");
void wbxml_El28(struct el56 *p)
{
    void *q;

    switch (wbxml_g.cur->level) {
    case 2:
        wbxml_Concat(&p->a);
        break;
    case 27:
        p->meta = q = wbxml_Alloc(24);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMetInf, q);
        break;
    case 12:
        q = wbxml_AllocLink(52, &p->list);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElItem, q);
        break;
    case 29:
        wbxml_Concat(&p->b);
        break;
    case 9:
        p->cred = q = wbxml_Alloc(76);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMeta, q);
        break;
    case 31:
        p->flags2 |= 1;
        break;
    case 32:
        p->flags2 |= 2;
        break;
    case 28:
    case 33:
        p->flags |= 2;
        wbxml_Suspend();
        break;
    }
}

struct el88 {
    char pad00[20];
    unsigned char kind;
    unsigned char flags;
    char pad16[2];
    unsigned char flags2;
    char pad19[3];
    struct wbxml_in a;
    void *cred;
    struct wbxml_in b;
    struct wbxml_in c;
    void *meta;
    struct wbxml_in d;
    void *list;
    struct wbxml_in e;
    void *list1;
    void *list2;
};

void wbxml_El7(struct el88 *p) __asm__("FUN_080c8334");
void wbxml_El7(struct el88 *p)
{
    void *q;

    switch (wbxml_g.cur->level) {
    case 2:
        wbxml_Concat(&p->a);
        break;
    case 26:
        p->cred = q = wbxml_Alloc(76);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElCred, q);
        break;
    case 6:
        wbxml_Concat(&p->b);
        break;
    case 4:
        wbxml_Concat(&p->c);
        break;
    case 27:
        p->meta = q = wbxml_Alloc(24);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMetInf, q);
        break;
    case 1:
        wbxml_Concat(&p->d);
        break;
    case 12:
        q = wbxml_AllocLink(52, &p->list);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElItem, q);
        break;
    case 5:
        wbxml_Concat(&p->e);
        break;
    case 10:
        q = wbxml_AllocLink(12, &p->list1);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ConcatAt4, q);
        break;
    case 11:
        q = wbxml_AllocLink(12, &p->list2);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ConcatAt4, q);
        break;
    case 7:
        p->flags |= 2;
        wbxml_Suspend();
        break;
    }
}

struct el76 {
    char pad00[20];
    unsigned char kind;
    unsigned char flags;
    char pad16[2];
    unsigned char flags2;
    char pad19[3];
    struct wbxml_in a;
    void *meta;
    void *cred;
    char x2c[16];
    char x3c[16];
};

void wbxml_El21(struct el76 *p) __asm__("FUN_080c8440");
void wbxml_El21(struct el76 *p)
{
    void *q;

    switch (wbxml_g.cur->level) {
    case 2:
        wbxml_Concat(&p->a);
        break;
    case 27:
        p->meta = q = wbxml_Alloc(24);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMetInf, q);
        break;
    case 9:
        p->cred = q = wbxml_Alloc(76);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMeta, q);
        break;
    case 3:
        wbxml_Push((void (*)(void *))wbxml_ElTarget, p->x2c);
        break;
    case 8:
        wbxml_Push((void (*)(void *))wbxml_ElSource, p->x3c);
        break;
    case 31:
        p->flags2 |= 1;
        break;
    case 21:
        p->flags |= 2;
        wbxml_Suspend();
        break;
    case 36:
        break;
    default:
        if (p->flags & 1) {
            struct wbxml_arena *n = wbxml_NewPkt(76);

            if (n == 0)
                return;
            n->kind = 21;
            wbxml_g.cur->frames[wbxml_g.cur->sp].arg = n;
            wbxml_Suspend();
        }
        wbxml_g.cur->arena = 0;
        wbxml_NewElement();
        break;
    }
}

struct el28 {
    char pad00[20];
    unsigned char kind;
    unsigned char flags;
    char pad16[2];
    unsigned char flags2;
};

void wbxml_El15(struct el28 *p) __asm__("FUN_080c8588");
void wbxml_El15(struct el28 *p)
{
    switch (wbxml_g.cur->level) {
    case 20:
        p->flags2 |= 32;
        break;
    case 15:
        p->flags |= 2;
        wbxml_Suspend();
        break;
    case 7:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 28:
    case 33:
    case 35:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
        if (p->flags & 1) {
            struct el28 *n = wbxml_NewPkt(28);

            if (n == 0)
                return;
            n->kind = 15;
            n->flags2 = p->flags2;
            wbxml_g.cur->frames[wbxml_g.cur->sp].arg = n;
            wbxml_Suspend();
        }
        wbxml_g.cur->arena = 0;
        wbxml_NewElement();
        break;
    }
}

void wbxml_El17(struct el28 *p) __asm__("FUN_080c8674");
void wbxml_El17(struct el28 *p)
{
    switch (wbxml_g.cur->level) {
    case 17:
        p->flags |= 2;
        wbxml_Suspend();
        break;
    case 15:
    case 16:
        if (p->flags & 1) {
            struct el28 *n = wbxml_NewPkt(28);

            if (n == 0)
                return;
            n->kind = 17;
            wbxml_g.cur->frames[wbxml_g.cur->sp].arg = n;
            wbxml_Suspend();
        }
        wbxml_g.cur->arena = 0;
        wbxml_NewElement();
        break;
    }
}

struct el108 {
    char pad00[20];
    unsigned char kind;
    unsigned char flags;
    char pad16[2];
    unsigned char flags2;
    char pad19[3];
    struct wbxml_in a;
    void *meta;
    void *cred;
    struct wbxml_in b;
    struct wbxml_in c;
    char x3c[16];
    char x4c[16];
    struct wbxml_in d;
    struct wbxml_in e;
};

void wbxml_El16(struct el108 *p) __asm__("FUN_080c870c");
void wbxml_El16(struct el108 *p)
{
    void *q;

    switch (wbxml_g.cur->level) {
    case 27:
        p->meta = q = wbxml_Alloc(24);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMetInf, q);
        break;
    case 9:
        p->cred = q = wbxml_Alloc(76);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMeta, q);
        break;
    case 13:
        wbxml_Concat(&p->a);
        break;
    case 34:
        wbxml_Concat(&p->b);
        break;
    case 14:
        wbxml_Concat(&p->c);
        break;
    case 3:
        wbxml_Push((void (*)(void *))wbxml_ElTarget, p->x3c);
        break;
    case 8:
        wbxml_Push((void (*)(void *))wbxml_ElSource, p->x4c);
        break;
    case 18:
        wbxml_Concat(&p->d);
        break;
    case 19:
        wbxml_Concat(&p->e);
        break;
    case 31:
        p->flags2 |= 1;
        break;
    case 16:
        p->flags |= 2;
        wbxml_Suspend();
        break;
    }
}

struct el36 {
    char pad00[20];
    unsigned char kind;
    unsigned char flags;
    char pad16[2];
    unsigned char flags2;
    char pad19[3];
    struct wbxml_in a;
};

void wbxml_ElDefault(struct el36 *p) __asm__("FUN_080c8800");
void wbxml_ElDefault(struct el36 *p)
{
    switch (wbxml_g.cur->level) {
    case 2:
        wbxml_Concat(&p->a);
        break;
    case 31:
        p->flags2 |= 1;
        break;
    default:
        wbxml_Repeat(0);
        {
            struct wbxml *t = wbxml_g.cur;

            if (t->state == 3 && p->kind == t->level) {
                p->flags |= 2;
                wbxml_Suspend();
            }
        }
        break;
    }
}

struct wbxml_anchor {
    struct wbxml_in last;
    struct wbxml_in next;
};

struct wbxml_mem {
    int shared;
    struct wbxml_in free;
    struct wbxml_in id;
};

struct wbxml_meta {
    struct wbxml_anchor *anchor;
    struct wbxml_mem *mem;
    void *emi;
    struct wbxml_in s0c;
    struct wbxml_in s14;
    struct wbxml_in s1c;
    struct wbxml_in s24;
    struct wbxml_in s2c;
    struct wbxml_in s34;
    struct wbxml_in s3c;
    struct wbxml_in s44;
};

void wbxml_ElAnchor(struct wbxml_anchor *p) __asm__("FUN_080c895c");
void wbxml_ElMem(struct wbxml_mem *p) __asm__("FUN_080c8990");

void wbxml_ElMeta(struct wbxml_meta *p) __asm__("FUN_080c888c");
void wbxml_ElMeta(struct wbxml_meta *p)
{
    void *q;

    switch (wbxml_g.cur->level) {
    case 55:
        p->anchor = q = wbxml_Alloc(16);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElAnchor, q);
        break;
    case 68:
        p->mem = q = wbxml_Alloc(20);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMem, q);
        break;
    case 64:
        q = wbxml_AllocLink(12, &p->emi);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ConcatAt4, q);
        break;
    case 56:
        wbxml_Concat(&p->s0c);
        break;
    case 67:
        wbxml_Concat(&p->s14);
        break;
    case 62:
        wbxml_Concat(&p->s1c);
        break;
    case 63:
        wbxml_Concat(&p->s24);
        break;
    case 61:
        wbxml_Concat(&p->s2c);
        break;
    case 59:
        wbxml_Concat(&p->s34);
        break;
    case 60:
        wbxml_Concat(&p->s3c);
        break;
    case 71:
        wbxml_Concat(&p->s44);
        break;
    }
}

void wbxml_ElAnchor(struct wbxml_anchor *p)
{
    switch (wbxml_g.cur->level) {
    case 57:
        wbxml_Concat(&p->last);
        break;
    case 58:
        wbxml_Concat(&p->next);
        break;
    }
}

void wbxml_ElMem(struct wbxml_mem *p)
{
    switch (wbxml_g.cur->level) {
    case 65:
        wbxml_Concat(&p->free);
        break;
    case 66:
        wbxml_Concat(&p->id);
        break;
    case 70:
        p->shared = 1;
        break;
    }
}

struct wbxml_data {
    unsigned char type;
    struct wbxml_data *ext;
    struct wbxml_in in;
};

void wbxml_ElData(struct wbxml_data *p) __asm__("FUN_080c89e0");
void wbxml_ElData(struct wbxml_data *p)
{
    struct wbxml *t = wbxml_g.cur;

    switch (t->level) {
    case 1:
        if (p->type == 1 || p->type == 2) {
            struct wbxml_in *s = &wbxml_g.sub->str;

            if (t->state == 2 && p->in.len != 0) {
                struct wbxml_data *q = wbxml_Alloc(24);

                if (q == 0)
                    break;
                q->type = p->type;
                p->ext = q;
                p = q;
                wbxml_g.cur->frames[wbxml_g.cur->sp].arg = q;
            }
            wbxml_Concat(&p->in);
            if (wbxml_g.cur->state == 3 && s->type == 4)
                p->type = 2;
        }
        break;
    case 55:
        p->type = 3;
        wbxml_Push((void (*)(void *))wbxml_ElAnchor, &p->in);
        break;
    }
}

struct wbxml_sitem {
    char pad00[4];
    struct wbxml_data data;
    char pad14[8];
    void *meta;
    void *target;
    void *source;
    unsigned char flags;
};

void wbxml_ElItem(struct wbxml_sitem *p) __asm__("FUN_080c8aac");
void wbxml_ElItem(struct wbxml_sitem *p)
{
    void *q;

    switch (wbxml_g.cur->level) {
    case 1:
        p->data.type = 1;
        wbxml_Push((void (*)(void *))wbxml_ElData, &p->data);
        break;
    case 9:
        p->meta = q = wbxml_Alloc(76);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElMeta, q);
        break;
    case 3:
        p->target = q = wbxml_Alloc(16);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElTarget, q);
        break;
    case 8:
        p->source = q = wbxml_Alloc(16);
        if (q != 0)
            wbxml_Push((void (*)(void *))wbxml_ElSource, q);
        break;
    case 37:
        p->flags |= 64;
        break;
    }
}

struct wbxml_meta2 {
    struct wbxml_in a;
    struct wbxml_in b;
    struct wbxml_in c;
};

void wbxml_ElMetInf(struct wbxml_meta2 *p) __asm__("FUN_080c8b5c");
void wbxml_ElMetInf(struct wbxml_meta2 *p)
{
    switch (wbxml_g.cur->level) {
    case 60:
        wbxml_Concat(&p->a);
        break;
    case 56:
        wbxml_Concat(&p->b);
        break;
    case 1:
        wbxml_Concat(&p->c);
        break;
    }
}

void wbxml_ElCred(void *p) __asm__("FUN_080c8ba8");
void wbxml_ElCred(void *p)
{
    if (wbxml_g.cur->level == 9)
        wbxml_Push((void (*)(void *))wbxml_ElMeta, p);
}

struct wbxml_loc {
    struct wbxml_in uri;
    struct wbxml_in name;
};

void wbxml_ElTarget(struct wbxml_loc *p) __asm__("FUN_080c8bdc");
void wbxml_ElTarget(struct wbxml_loc *p)
{
    switch (wbxml_g.cur->level) {
    case 30:
        wbxml_Concat(&p->uri);
        break;
    case 0:
        wbxml_Concat(&p->name);
        break;
    }
}

void wbxml_ElSource(struct wbxml_loc *p) __asm__("FUN_080c8c14");
void wbxml_ElSource(struct wbxml_loc *p)
{
    switch (wbxml_g.cur->level) {
    case 30:
        wbxml_Concat(&p->uri);
        break;
    case 0:
        wbxml_Concat(&p->name);
        break;
    }
}

void *wbxml_GrammarType(unsigned char *p) __asm__("FUN_080c8c4c");
void *wbxml_GrammarType(unsigned char *p)
{
    void *r = 0;

    if ((p[21] & 3) == 2)
        return wbxml_gt4228;
    switch (p[20]) {
    case 22: case 23: case 24: case 42: r = wbxml_gt41c8; break;
    case 25: r = wbxml_gt4168; break;
    case 28: case 33: r = wbxml_gt40fc; break;
    case 45: r = wbxml_gt4048; break;
    case 35: r = wbxml_gt3fc4; break;
    case 7: r = wbxml_gt3ef8; break;
    case 21: r = wbxml_gt3e98; break;
    case 16: r = wbxml_gt3d84; break;
    case 15: case 17: r = wbxml_gt3d6c; break;
    case 12: r = wbxml_gt3b8c; break;
    }
    return r;
}

int wbxml_GrammarDecode(unsigned char kind) __asm__("FUN_080c8d14");
int wbxml_GrammarDecode(unsigned char kind)
{
    int r;
    unsigned char n;

    if (kind == 10) {
        struct wbxml_in *e = wbxml_g.cur->in;
        struct wbxml_in *t = e;

        r = 1;
        if (*(unsigned char *)e == 0)
            return 1;
        n = wbxml_PopByte();
        do {
            switch (n) {
            case 0:
                r = wbxml_OutTag(1, 0);
                break;
            case 1:
                wbxml_g.cur->in++;
                switch (*(unsigned char *)t) {
                case 2:
                    r = wbxml_DecodeOpaque(4);
                    break;
                case 1:
                    r = wbxml_DecodeOpaque(3);
                    break;
                case 3:
                    r = wbxml_DecodeTable(wbxml_tbl55, 55);
                    break;
                }
                wbxml_g.cur->in = e;
                break;
            case 2:
                r = wbxml_OutTag(1, 1);
                break;
            default:
                return 1;
            }
            n++;
        } while (r);
done:
        wbxml_PushByte(n - 1);
        return 0;
    } else {
        unsigned char mask = *(unsigned char *)wbxml_g.cur->in;

        r = 1;
        n = wbxml_PopByte();
        for (;;) {
            if (n > 7)
                return 1;
            switch ((1 << n) & mask) {
            case 1: r = wbxml_OutTag(31, 2); break;
            case 2: r = wbxml_OutTag(32, 2); break;
            case 4: r = wbxml_OutTag(38, 2); break;
            case 8: r = wbxml_OutTag(39, 2); break;
            case 32: r = wbxml_OutTag(20, 2); break;
            case 64: r = wbxml_OutTag(37, 2); break;
            }
            if (!r)
                goto done;
            n++;
        }
    }
}
