#ifndef BTIO_H
#define BTIO_H
#include "btprof.h"
#include "btch.h"
#include "dlist.h"

struct btio_lnk;

struct btio_sdpRec {
    struct dl dl;
    unsigned char nattr;
    const void *attrs;
    int f10;
    char pad14[0x24 - 0x14];
};

struct btio_lnkEv {
    unsigned char code;
    unsigned char reason;
    struct btio_lnk *lnk;
    void *data;
    unsigned char status;
};

struct btio_ring {
    char *start;
    char *end;
    int f8;
    int fc;
    unsigned short count;
};

struct btio_dev {
    int f0;
    unsigned char flags;
    unsigned char excl;
    unsigned char up;
    unsigned char f7;
    struct bt_ch ch;
    unsigned char f8c;
    unsigned char f8d;
    unsigned char f8e;
    unsigned char f8f;
    unsigned char f90;
    unsigned char f91;
    unsigned char f92;
    unsigned char f93;
    unsigned char f94;
    unsigned char f95;
    unsigned char f96;
    unsigned char f97[0x9c - 0x97];
    short f9c;
    unsigned char f9e;
    unsigned char f9f[0xa4 - 0x9f];
    struct btio_lnk {
        int f0;
        int f4;
        void (*event)(struct btio_lnkEv *ev);
        int fc;
        int link;
    } lnk;
    unsigned char lk[0x140 - 0xb8];
    struct dl q;
    union {
        unsigned char chn;
        struct btio_srv {
            unsigned char used;
            const char *name;
            unsigned short nameLen;
            unsigned short refs;
            void *rec;
        } *srv;
    } u;
    struct btio_sdp {
        unsigned char f0[8];
        int link;
        unsigned char fc;
        unsigned char fd[3];
        const char *req;
        unsigned short reqLen;
        unsigned char f16[2];
        void (*cb)(unsigned char *ev);
        unsigned char f1c[0x2a - 0x1c];
        unsigned short f2a;
        unsigned short f2c;
        unsigned char f2e;
        unsigned char f2f[0x38 - 0x2f];
        unsigned char *val;
    } sdp;
    char pad188[0x1bc - 0x188];
    int f1bc;
    unsigned char *name;
    void *owner;
    void (*cb)(int *ev, void *ctx);
    void *ctx;
    unsigned char addr[6];
    char pad1d6[0x1d8 - 0x1d6];
    void *user;
    int f1dc;
    int f1e0;
    int f1e4;
    int f1e8;
    struct btio_ring *rx;
    struct btio_ring *tx;
};

struct btio_ev {
    int code;
    char *addr;
    int arg;
    int pad[3];
};

struct btio_slot {
    int used;
    void (*cb)(struct btio_ev *ev, void *ctx);
    void *ctx;
    int fc;
    struct btio_dev *dev;
};

extern struct btio_dev btio_devs[9] __asm__("d_083d1b8c");
extern struct btio_slot btio_slots[3] __asm__("d_083d3030");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int btio_devRelease(struct btio_dev *d) __asm__("FUN_08226bfc");
int btio_devWrite(struct btio_dev *d, void *buf) __asm__("FUN_08226c54");
void btio_devDrop(struct btio_dev *d) __asm__("FUN_0820e880");
void btio_error(struct btio_dev *d, int err) __asm__("FUN_0820e800");

char *bt_addr2str(const void *addr, char *buf) __asm__("FUN_081e98cc");

void btio_devInit(void) __asm__("FUN_0820e0e0");
void btio_devSetOwner(void *owner, const char *name) __asm__("FUN_0820e088");
struct btio_dev *btio_devClaim(const char *name, void *user, int excl) __asm__("FUN_0820df38");
int btio_devDisconnect(struct btio_dev *d, const char *addr) __asm__("FUN_0820e4c4");

int btio_lnkRelease(struct btio_lnk *lnk, int link, int reason, int b) __asm__("FUN_081f0674");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void btio_notify(int code, const void *addr, int arg) __asm__("FUN_0820ddec");
short ring_read(struct btio_ring *r, int a, short n) __asm__("FUN_08212b0a");
short ring_consume(struct btio_ring *r, int a, short n) __asm__("FUN_08212ab8");
void ring_reset(struct btio_ring *r) __asm__("FUN_08212b58");
void ring_flush(struct btio_ring *r) __asm__("FUN_08212a80");
void ring_commit(struct btio_ring *r, short n) __asm__("FUN_08212ba2");

int btio_lnkOpen(struct btio_lnk *lnk, void *addr, unsigned char *req, int *link) __asm__("FUN_081f0514");
void btio_lnkEvent(struct btio_lnkEv *ev) __asm__("FUN_0820e8b4");
int btio_write(struct btio_dev *d, void *buf) __asm__("FUN_0820dec8");
void btio_send(struct btio_dev *d, void *buf) __asm__("FUN_0820df04");
int btio_status(int r) __asm__("FUN_0820e9c4");

#endif
