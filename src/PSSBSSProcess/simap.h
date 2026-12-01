#ifndef SIMAP_H
#define SIMAP_H

struct simap_h {
    int f0;
    void *p;
};

struct simap {
    struct simap *next;
    struct simap *prev;
    void (*handler)(void);
    int fc;
    char f10[0x1c - 0x10];
    char ch[0x130 - 0x1c];
    char f130[0x29a - 0x130];
    unsigned short f29a;
    char pad29c[0x460 - 0x29c];
    void *arg;
    unsigned int state;
    int link;
    int f46c;
    int (*cb)(void *p, void *arg);
    int f474;
    int f478;
    int f47c;
    struct simap_h *owner;
    int used;
};

struct simap_addr {
    unsigned char b[6];
};

struct simap_req {
    unsigned char type;
    unsigned char f1;
    unsigned short f2;
};

struct simap_ev {
    unsigned char code;
    unsigned char reason;
    struct simap *p;
    int link;
    char status;
    char pad[19];
};

extern struct simap simap_tbl[1] __asm__("d_083d30bc");
extern void *simap_appCb __asm__("d_083d30b8");
extern void (*simap_evCb)(void *p, int a) __asm__("d_083d3544");
extern int simap_enabled __asm__("d_083b73c8");
extern int simap_count __asm__("d_083b73c4");

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int simap_notify(struct simap *p) __asm__("FUN_08211256");
void simap_handler(struct simap_ev *ev) __asm__("FUN_08211440");

#endif
