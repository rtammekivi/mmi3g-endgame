/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"
#include "btstack.h"

extern unsigned short bt_coreCfgA __asm__("d_083d918c");
extern unsigned short bt_coreCfgB __asm__("d_083d918e");

unsigned short bt_connFind(unsigned short handle) __asm__("FUN_081eb864");

int bt_coreCmdDone(unsigned short op) __asm__("FUN_081ea7c8");

int bt_coreCmdDone(unsigned short op)
{
    unsigned short i;

    if (op == 0x4f01)
        op = bt_coreCfgB;
    else if (op == 0x8f00)
        op = bt_coreCfgA;
    i = bt_connFind(op);
    if (i == 0xffff)
        return 1;
    bt_glob.conn[i].flags |= 2;
    bt_coreKick();
    return 0;
}
