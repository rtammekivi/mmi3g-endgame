#include "bttimer.h"

struct bt_coreMsg {
    struct dl dl;
    unsigned char op[2];
    unsigned char f10;
};

struct bt_coreTimer {
    char pad0[0x14];
    void (*cb)(void);
    char pad18[8];
    int f20;
    void (*f24)(unsigned char id);
    void (*f28)(unsigned short op);
    void (*f2c)(unsigned char ev, void *arg);
};

struct bt_coreEv {
    int status;
    int f4;
    int f8;
};

void bt_coreNotify(int ev, struct bt_coreEv *e) __asm__("FUN_081ed320");

extern unsigned char bt_coreState __asm__("d_083d9188");
extern struct dl bt_coreRegs __asm__("d_083d9190");
extern struct bt_coreTimer bt_coreTimer __asm__("d_083d91a8");
extern struct bt_timer bt_coreTmr __asm__("d_083d91b0");
extern struct dl bt_coreListA __asm__("d_083d8ea4");
extern struct dl bt_coreListB __asm__("d_083d8eac");
extern struct dl bt_coreTxQ __asm__("d_083d8eb4");
extern struct dl bt_corePendQ __asm__("d_083d8ebc");
extern struct bt_coreMsg bt_coreCmd __asm__("d_083d8f64");
extern unsigned char bt_coreUp __asm__("d_083d9068");

int bt_coreQueue(unsigned short op, unsigned char f, struct bt_coreMsg *m, int now) __asm__("FUN_081ea4c4");
void bt_coreRestart(void) __asm__("FUN_081ea298");
void bt_coreKick(void) __asm__("FUN_081a93d0");
