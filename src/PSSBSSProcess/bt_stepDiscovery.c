/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_step_event {
    int type;
    int f4;
    unsigned char *f8;
    int pad[3];
};

extern int bt_discState __asm__("d_083b69c8");
extern unsigned char *bt_discBuf __asm__("d_083b69cc");
extern unsigned char *bt_discCur __asm__("d_083b69d0");
extern int bt_discIdx __asm__("d_083b69d4");
extern int bt_discCount __asm__("d_083b69d8");
extern unsigned char *bt_discList __asm__("d_083b69dc");
extern unsigned char bt_discCmd[3] __asm__("d_083b8754");

int btmgr_devCount(void) __asm__("FUN_08202b94");
int btmgr_devList(unsigned char *list) __asm__("FUN_08202afc");
unsigned short btmgr_handleByAddr(unsigned char *addr) __asm__("FUN_08202968");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");

int bt_stepDiscovery(int id) __asm__("FUN_081d6660");

int bt_stepDiscovery(int id)
{
    struct bt_step_event ev;
    struct bt_step_event done;
    struct bt_step_event res;
    int ret = 1;
    int i;
    int off;
    unsigned short h;

    switch (bt_discState) {
    case 0:
        bt_discCount = btmgr_devCount();
        if (bt_discCount == 0) {
            done.type = 17;
            done.f4 = 0;
            done.f8 = 0;
            bt_entries[id].callback(&done, bt_entries[id].ctx);
            bt_resetEntry(id);
            bt_discCount = 0;
            bt_discCmd[0] = 0;
            bt_discCmd[1] = 0;
            bt_discCmd[2] = 0;
            bt_discState = 0;
            bt_discBuf = 0;
            bt_discCur = 0;
            bt_discIdx = 0;
            bt_discList = 0;
            break;
        }
        bt_discList = internStarRec_PAL_malloc(bt_discCount * 20);
        if (bt_discList == 0) {
            ev.type = 18;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_resetEntry(id);
            ret = 2;
            bt_discCount = 0;
            bt_discCmd[0] = 0;
            bt_discCmd[1] = 0;
            bt_discCmd[2] = 0;
            bt_discState = 0;
            bt_discBuf = 0;
            bt_discCur = 0;
            bt_discIdx = 0;
            bt_discList = 0;
            break;
        }
        bt_discBuf = internStarRec_PAL_malloc(bt_discCount * 23);
        if (bt_discBuf == 0) {
            ev.type = 18;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_resetEntry(id);
            ret = 2;
            bt_discCmd[0] = 0;
            bt_discCmd[1] = 0;
            bt_discBuf = 0;
            bt_discCmd[2] = 0;
            bt_discCount = 0;
            bt_discState = 0;
            bt_discList = 0;
            bt_discCur = 0;
            bt_discIdx = 0;
            internStarRec_PAL_free(bt_discList);
            break;
        }
        bt_discState = 1;
        bt_discCur = bt_discBuf;
        break;
    case 1:
        btmgr_devList(bt_discList);
        i = 0;
        if (i < bt_discCount) {
            off = 0;
            do {
                i++;
                StarRec_PAL_memcpy(bt_discCur, bt_discList + off, 18);
                bt_discCur[18] = bt_discList[off + 18];
                bt_discCur[19] = bt_discList[off + 19];
                bt_discCur += 23;
                off += 20;
            } while (i < bt_discCount);
        }
        bt_discState = 2;
        bt_discCur = bt_discBuf;
    case 2:
        h = btmgr_handleByAddr(bt_discCur);
        if (h == 0) {
            ev.type = 18;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_resetEntry(id);
            bt_discCmd[0] = 0;
            bt_discCmd[1] = 0;
            bt_discCmd[2] = 0;
            bt_discState = 0;
            bt_discBuf = 0;
            bt_discCur = 0;
            bt_discIdx = 0;
            bt_discList = 0;
            bt_discCount = 0;
            internStarRec_PAL_free(bt_discBuf);
            internStarRec_PAL_free(bt_discList);
            break;
        }
        bt_discCmd[0] = h;
        bt_discCmd[1] = h >> 8;
        if (bt_hciCommand(0x1405, 2, bt_discCmd, 14) == 0) {
            bt_discState = 3;
            bt_entries[id].f8 = 0;
            break;
        }
        ev.type = 18;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        bt_discCmd[0] = 0;
        bt_discCmd[1] = 0;
        bt_discCmd[2] = 0;
        bt_discCur = 0;
        bt_discState = 0;
        bt_discBuf = 0;
        bt_discIdx = 0;
        bt_discCount = 0;
        bt_discList = 0;
        internStarRec_PAL_free(bt_discBuf);
        internStarRec_PAL_free(bt_discList);
        break;
    case 3:
        if (bt_entries[id].f8 == 0)
            break;
        switch (bt_entries[id].f8) {
        case 9:
            bt_discCur[20] = bt_entries[id].b16[(int)bt_entries[id].f36 - 1];
            break;
        case 10:
            bt_discCur[20] = 0xff;
            break;
        }
        bt_discState = 4;
        break;
    case 4:
        h = btmgr_handleByAddr(bt_discCur);
        if (h == 0) {
            ev.type = 18;
            bt_discState = 0;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_discState = 0;
            bt_discCmd[0] = 0;
            bt_discCmd[1] = 0;
            bt_discCmd[2] = 0;
            bt_discCur = 0;
            bt_discBuf = 0;
            bt_discIdx = 0;
            bt_discList = 0;
            bt_discCount = 0;
            internStarRec_PAL_free(bt_discBuf);
            internStarRec_PAL_free(bt_discList);
            break;
        }
        bt_discCmd[0] = h;
        bt_discCmd[1] = h >> 8;
        bt_discCmd[2] = 0;
        if (bt_hciCommand(0xc2d, 3, bt_discCmd, 14) == 0) {
            bt_discState = 5;
            bt_entries[id].f8 = 0;
            break;
        }
        bt_discCmd[2] = 0;
        bt_discCmd[0] = 0;
        bt_discCmd[1] = 0;
        bt_discState = 0;
        bt_discBuf = 0;
        bt_discCur = 0;
        bt_discIdx = 0;
        bt_discList = 0;
        bt_discCount = 0;
        ev.type = 18;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        internStarRec_PAL_free(bt_discBuf);
        internStarRec_PAL_free(bt_discList);
        break;
    case 5:
        if (bt_entries[id].f8 == 0)
            break;
        switch (bt_entries[id].f8) {
        case 9:
            bt_discCur[21] = bt_entries[id].b16[(int)bt_entries[id].f36 - 1];
            break;
        case 10:
            bt_discCur[21] = 0xff;
            break;
        }
        bt_discState = 6;
        break;
    case 6:
        h = btmgr_handleByAddr(bt_discCur);
        if (h == 0) {
            ev.type = 18;
            bt_discState = 0;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_discState = 0;
            bt_discCmd[0] = 0;
            bt_discCmd[1] = 0;
            bt_discCmd[2] = 0;
            bt_discBuf = 0;
            bt_discCur = 0;
            bt_discIdx = 0;
            bt_discList = 0;
            bt_discCount = 0;
            internStarRec_PAL_free(bt_discBuf);
            internStarRec_PAL_free(bt_discList);
            break;
        }
        bt_discCmd[0] = h;
        bt_discCmd[1] = h >> 8;
        if (bt_hciCommand(0x1403, 2, bt_discCmd, 14) == 0) {
            bt_discState = 7;
            bt_entries[id].f8 = 0;
            break;
        }
        bt_discCmd[0] = 0;
        bt_discCmd[1] = 0;
        bt_discCmd[2] = 0;
        bt_discState = 0;
        bt_discBuf = 0;
        bt_discCur = 0;
        bt_discIdx = 0;
        bt_discList = 0;
        bt_discCount = 0;
        ev.type = 18;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        internStarRec_PAL_free(bt_discBuf);
        internStarRec_PAL_free(bt_discList);
        break;
    case 7:
        if (bt_entries[id].f8 == 0)
            break;
        switch (bt_entries[id].f8) {
        case 9:
            bt_discCur[22] = bt_entries[id].b16[(int)bt_entries[id].f36 - 1];
            break;
        case 10:
            bt_discCur[21] = 0;
            break;
        }
        bt_discState = 8;
        bt_discIdx++;
        break;
    case 8:
        if (bt_discCount <= bt_discIdx) {
            res.type = 17;
            res.f4 = bt_discIdx;
            res.f8 = bt_discBuf;
            bt_entries[id].callback(&res, bt_entries[id].ctx);
            bt_resetEntry(id);
            bt_discCmd[0] = 0;
            bt_discCmd[1] = 0;
            bt_discCmd[2] = 0;
            bt_discBuf = 0;
            bt_discState = 0;
            bt_discIdx = 0;
            bt_discCur = 0;
            bt_discCount = 0;
            bt_discList = 0;
            internStarRec_PAL_free(bt_discBuf);
            internStarRec_PAL_free(bt_discList);
            break;
        }
        bt_discCur += 23;
        bt_discState = 2;
        break;
    }
    return ret;
}
