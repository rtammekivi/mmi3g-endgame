/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_req {
    char pad00[0x08];
    unsigned char f08;
    char pad09[0x0c - 0x09];
    struct bt_lnk *f0c;
    char pad10[0x18 - 0x10];
    struct bt_lnk *f18;
    void (*f1c)(void *);
    struct bt_lnk *f20;
    char pad24[0x2c - 0x24];
    int f2c;
    char pad30[0x38 - 0x30];
    unsigned char f38;
};

void FUN_081ec764(void *c) __asm__("FUN_081ec764");
void bt_lnkConnDone(struct bt_lnk *l, unsigned char ev) __asm__("FUN_081eec28");
void FUN_081f34b0(struct bt_lnk *l) __asm__("FUN_081f34b0");
void FUN_081f32d8(struct bt_lnk *l, int x) __asm__("FUN_081f32d8");
void FUN_081ee444(struct bt_lnk *l) __asm__("FUN_081ee444");
void FUN_081ee2f4(struct bt_lnk *l) __asm__("FUN_081ee2f4");
void FUN_081f1a00(void *c, unsigned char ev) __asm__("FUN_081f1a00");

int bt_lnkReqDrop(struct bt_lnk *l, unsigned char op, struct bt_req *c) __asm__("FUN_081eed44");

int bt_lnkReqDrop(struct bt_lnk *l, unsigned char op, struct bt_req *c)
{
    struct bt_req *p = c;
    bt_glob.f31 = 2;
    switch (op) {
    case 17:
        if (c->f18 == l)
            FUN_081ec764(c);
        break;
    case 33:
        if ((void *)&l->s0c == (void *)c)
            return 1;
        break;
    case 42:
        if ((void *)&l->s30 == (void *)c)
            return 1;
        break;
    case 40:
        if ((void *)&l->s24 == (void *)c)
            return 1;
        break;
    case 26:
        if (c->f18 == l) {
            c->f2c = 1;
            bt_glob.req = c;
            bt_glob.f30 = c->f38;
            c->f1c(&bt_glob.f30);
            return 1;
        }
        break;
    case 5:
        if ((void *)p == (void *)l) {
            bt_lnkConnDone(l, 7);
            return 1;
        }
        break;
    case 6:
    case 7:
        if ((void *)p == (void *)l) {
            bt_lnkConnDone(l, 4);
            return 1;
        }
        break;
    case 8:
        if ((void *)p == (void *)l)
            return 1;
        break;
    case 9:
        if (p->f0c == l) {
            __asm__ ("" : : : "r9");
            FUN_081f34b0(l);
            p->f08 = 0;
            return 1;
        }
        break;
    case 13:
        if (p->f0c == l) {
            l->f7b = 1;
            FUN_081f32d8(l, 0);
            p->f08 = 0;
            return 1;
        }
        break;
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        if ((void *)p == (void *)l) {
            l->busy = 8;
            bt_glob.reqSt = 0;
            l->mode = 0;
            FUN_081ee444(l);
            return 1;
        }
        break;
    case 24:
        if ((void *)p == (void *)l) {
            l->busy = 8;
            FUN_081ee2f4(l);
            return 1;
        }
        break;
    case 27:
        if (c->f20 == l) {
            FUN_081f1a00(c, 16);
            return 1;
        }
        break;
    case 28:
    case 29:
        if (c->f20 == l) {
            FUN_081f1a00(c, 5);
            return 1;
        }
        break;
    default:
        break;
    }
    return 0;
}
