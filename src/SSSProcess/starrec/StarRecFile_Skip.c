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

int read_ni1(int slot, void *data, int count);
int skip_ni1(int slot, int count);
void StarRecFile_Close(int slot) __asm__("FUN_080ffd28");
int StarRecFile_Check(int slot, int open) __asm__("FUN_080ffd68");
int StarRecFile_Verify(int slot, void *data, int type, int type2, int size) __asm__("FUN_080fff84");
int StarRecFile_Skip(int slot) __asm__("FUN_08100468");

static inline int StarRecFile_GetPackedSize(int slot, int type, int *size)
{
    char c;
    int count = 0;
    int err = 0;
    int value;
    int total;
    int n;
    int unit;
    int i;

    *size = 0;
    n = read_ni4(slot, &count, 1);
    total = 0;
    if (n != 1)
        err = 1;
    if (err == 0) {
        if (type == 11) {
            count++;
            for (i = 0; i < count; i++) {
                if (read_ni1(slot, &c, 1) != 1) {
                    err = 1;
                    i = count;
                }
            }
            total = StarRecFile_slots[slot]->size;
        } else {
            for (i = 0; i < count; i++) {
                if (read_ni4(slot, &value, 1) != 1) {
                    err = 1;
                    i = count;
                } else {
                    int itemType = value;

                    unit = StarRecFile_GetTypeSize(itemType);
                    if (unit == 0) {
                        err = 8;
                        i = count;
                    } else if (StarRecFile_IsPacked(itemType)) {
                        i++;
                        if (i < count) {
                            if (read_ni4(slot, &value, 1) != 1) {
                                err = 1;
                                i = count;
                            }
                            total += unit * -(signed char)value;
                        } else {
                            err = 8;
                            i = count;
                        }
                    } else {
                        total += unit;
                    }
                }
            }
            if (err == 0) {
                for (i = 0; i < 3; i++) {
                    if (StarRecFile_slots[slot]->dims[i] != 0)
                        total *= StarRecFile_slots[slot]->dims[i];
                    else
                        i = 3;
                }
            }
        }
        if (err == 0)
            *size = total;
    }
    return err;
}

int StarRecFile_Skip(int slot)
{
    int size = 0;
    int type;
    int ret;

    ret = StarRecFile_Check(slot, 1);
    if (ret != 0) {
        StarRecFile_Close(slot);
        return ret;
    }
    type = StarRecFile_slots[slot]->type;
    if (type == 10 || type == 11) {
        ret = StarRecFile_GetPackedSize(slot, type, &size);
        if (ret != 0) {
            StarRecFile_Close(slot);
            return ret;
        }
    } else {
        size = StarRecFile_slots[slot]->size;
    }
    if (skip_ni1(slot, size) != size) {
        StarRecFile_Close(slot);
        return 1;
    }
    ret = StarRecFile_Verify(slot, 0, 0, 0, 0);
    StarRecFile_Close(slot);
    return ret;
}
