#ifndef BTRAW_H
#define BTRAW_H
#include "dlist.h"

struct btraw_ev {
    int code;
    int a;
    int b;
};

struct btraw {
    struct dl dl;
    void (*event)(void *ev);
    int fc;
    void *buf;
    void (*cb)(struct btraw_ev *ev, void *ctx);
    void *ctx;
    unsigned int state;
    int link;
    int f24;
};

struct btraw_frame {
    int f0;
    int f4;
    int link;
    unsigned char type;
    void *data;
    unsigned short len;
    void (*event)(void *ev);
    unsigned char *cur;
    unsigned char cnt;
    char pad21[3];
    unsigned char *resp;
    char pad28[0x74 - 0x28];
    struct btraw *owner;
};

struct btraw_lev {
    unsigned char code;
    unsigned char reason;
    struct btraw *c;
    int link;
    unsigned char status;
    char pad[19];
};

struct btraw_peer {
    void *addr;
    short n;
};

struct btraw_words {
    unsigned short n;
    void *data;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void btraw_event(void *ev) __asm__("FUN_08210620");
void btraw_notify(struct btraw *c, struct btraw_ev *ev) __asm__("FUN_082104fc");
int btraw_disconnect(struct btraw *c) __asm__("FUN_08210518");
int btraw_lnkDrop(struct btraw *c, int link) __asm__("FUN_081f077c");
int btraw_lnkRelease(struct btraw *c, int link, int reason, int b) __asm__("FUN_081f0674");

void btraw_freeBuf(struct btraw *c) __asm__("FUN_082105d0");

#endif
