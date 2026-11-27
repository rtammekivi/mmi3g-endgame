#include "dlist.h"

struct cvc_core {
    struct dl dl;
    int f8;
    int fc;
    int (*handler)(void *ev);
    int f14;
};

struct cvc_dev {
    int f0;
    int f4;
    void (*sinkCallback)(const unsigned char *ev);
    char pad0c[0x2c - 0x0c];
    int f2c;
    char pad30[0x4c - 0x30];
    void (*callback)(struct cvc_dev *dev, void *ev);
    struct cvc_dev *self;
    struct cvc_core core;
    char pad6c[0xa4 - 0x6c];
    void *ctx;
};

extern struct cvc_dev *cvc_current __asm__("d_083d5e3c");

struct cvc_req {
    char pad0[0x08];
    struct cvc_req *req;
    char pad0c[0x1c - 0x0c];
    void (*cb)(struct cvc_req *r);
    unsigned short opcode;
    unsigned char len;
    char pad23;
    unsigned char *buf;
    unsigned char f28;
    char pad29[7];
    unsigned char f30;
    char pad31[0x3c - 0x31];
};

int bt_hciCmdSubmitPlain(struct cvc_req *r) __asm__("FUN_081f11ec");
void cvc_cmdDone(struct cvc_req *r) __asm__("FUN_08200a44");
void cvc_nop(void) __asm__("FUN_08200a94");
int cvc_event(void *ev) __asm__("FUN_08200aa4");
