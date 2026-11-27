#include "dlist.h"

struct obex_link;

struct obex_timer {
    int f0;
    int f4;
    struct obex_link *owner;
    void (*cb)(struct obex_timer *t);
};

struct obex_dev {
    char pad0[0x43];
    unsigned char f43;
    char pad44[0x2e];
    unsigned char f72;
};

struct obex_acl {
    char pad0[10];
    unsigned char addr[6];
    char pad10[0x10];
    struct obex_dev *dev;
};

struct obex_link {
    struct dl dl;
    void (*cb)(struct obex_link *l, unsigned char ev, int arg);
    struct obex_acl *acl;
    unsigned char f10;
    char pad11[3];
    int f14;
    unsigned short f18;
    char pad1a[2];
    int f1c;
    struct obex_acl *f20;
    int f24;
    int f28;
    void (*f2c)(const unsigned char *ev);
    int f30;
    struct obex_acl *f34;
    char f38[8];
    void (*f40)(const unsigned char *ev);
    char pad44[0x10];
    struct obex_acl *f54;
    char pad58[4];
    unsigned char flags;
    unsigned char f5d;
    char pad5e[2];
    struct obex_timer timer;
    char pad70[8];
    unsigned int f78;
    char f7c[8];
};

struct obex_mgr {
    int f0;
    int f4;
    void (*f8)(const unsigned char *ev);
    char padc[4];
    struct dl links;
    unsigned char f18;
    char pad19[3];
    int f1c;
    int f20;
    int f24;
    void (*f28)(const unsigned char *ev);
    char pad2c[4];
    int f30;
    unsigned char mode;
    unsigned char reqMode;
    char pad36[2];
    int f38;
    int f3c;
    unsigned short f40;
    unsigned short f42;
    unsigned char f44;
    char pad45;
    unsigned short f46;
    char pad48[0xc];
    void (*f54)(void *r);
};

extern struct obex_mgr obex_mgr __asm__("d_083d545c");
extern struct dl obex_links __asm__("d_083d546c");

int obex_linkConnected(struct obex_link *l) __asm__("FUN_081e6f10");
int obex_linkActive(struct obex_link *l) __asm__("FUN_081e6f58");
void obex_timerStop(struct obex_timer *t, int a) __asm__("FUN_081e9984");
void obex_timerStart(struct obex_timer *t, unsigned int ms, int a) __asm__("FUN_081e99e8");
