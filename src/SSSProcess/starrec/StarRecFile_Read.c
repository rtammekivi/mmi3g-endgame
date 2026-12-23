/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct StarRecFile {
    int f0[2];
    void *buf;
    int f12;
    int type;
    int f20[2];
    int dims[3];
    int size;
};

extern struct StarRecFile *StarRecFile_slots[] __asm__("d_081809c8");

int StarRecFile_Check(int slot, int open) __asm__("FUN_080ffd68");
int StarRecFile_Verify(int slot, void *data, int type, int type2, int size) __asm__("FUN_080fff84");

static inline void StarRecFile_Close(int slot)
{
    if (StarRecFile_slots[slot] != 0)
        STARREC_FREE(StarRecFile_slots[slot]->buf);
    STARREC_FREE(StarRecFile_slots[slot]);
}

int StarRecFile_Read(int slot, void *data, int type, int type2, int (*read)(int slot, void *data, int count))
{
    int ret = StarRecFile_Check(slot, 1);
    int count;
    int i;

    if (ret != 0) {
        StarRecFile_Close(slot);
        return ret;
    }
    if (StarRecFile_slots[slot]->dims[0] == 0) {
        StarRecFile_Close(slot);
        return 8;
    }
    for (i = 1; i < 3; i++) {
        if (StarRecFile_slots[slot]->dims[i] != 0) {
            StarRecFile_Close(slot);
            return 8;
        }
    }
    count = StarRecFile_slots[slot]->dims[0];
    if (read(slot, data, count) != count) {
        StarRecFile_Close(slot);
        return 1;
    }
    ret = StarRecFile_Verify(slot, data, type, type2, 0);
    StarRecFile_Close(slot);
    return ret;
}
