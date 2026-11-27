/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bttimer.h"

struct bt_coreBuf {
    struct dl dl;
    char pad8[36];
};

struct bt_corePool {
    struct dl free;
    struct bt_coreBuf buf[3];
};

extern unsigned short bt_coreCfgA __asm__("d_083d918c");
extern unsigned short bt_coreCfgB __asm__("d_083d918e");
extern struct dl bt_coreListA __asm__("d_083d8ea4");
extern struct dl bt_coreListB __asm__("d_083d8eac");
extern struct dl bt_coreListC __asm__("d_083d8eb4");
extern struct dl bt_coreListD __asm__("d_083d8ebc");
extern struct dl bt_coreListE __asm__("d_083d8ec4");
extern struct bt_corePool bt_corePool __asm__("d_083d8ecc");
extern unsigned short bt_coreMode __asm__("d_083d8f58");
extern unsigned char bt_coreUp __asm__("d_083d9068");

void bt_coreReset(void) __asm__("FUN_081ebafc");
int bt_coreOsInit(void) __asm__("FUN_082276b8");

int bt_coreInit(void) __asm__("FUN_081ea1c0");

int bt_coreInit(void)
{
    unsigned int i;

    bt_coreCfgA = 0x8efe;
    bt_coreCfgB = 0x4eff;
    bt_coreReset();
    bt_os_stopHw();
    bt_coreListC.prev = &bt_coreListC;
    bt_coreListC.next = &bt_coreListC;
    bt_coreListD.prev = &bt_coreListD;
    bt_coreListD.next = &bt_coreListD;
    bt_coreListE.prev = &bt_coreListE;
    bt_coreListE.next = &bt_coreListE;
    bt_coreListA.prev = &bt_coreListA;
    bt_coreListA.next = &bt_coreListA;
    bt_corePool.free.prev = &bt_corePool.free;
    bt_corePool.free.next = &bt_corePool.free;
    bt_coreListB.prev = &bt_coreListB;
    bt_coreListB.next = &bt_coreListB;
    for (i = 0; i < 3; i++)
        dl_insertTail(&bt_corePool.free, &bt_corePool.buf[i].dl);
    if (bt_coreOsInit() != 0) {
        bt_os_resumeHw();
        return 1;
    }
    bt_os_resumeHw();
    bt_coreMode = 2;
    bt_coreUp = 1;
    return 0;
}
