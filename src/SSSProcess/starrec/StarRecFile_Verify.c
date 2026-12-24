/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct StarRecFile {
    int f0[2];
    void *buf;
    int f12;
    int type;
    int f20[2];
    int dims[3];
    unsigned int size;
};

extern struct StarRecFile *StarRecFile_slots[] __asm__("d_081809c8");

int read_i4(int slot, void *data);
int StarRecFile_GetTypeSize(int type) __attribute__((const));
void StarRecFile_Close(int slot) __asm__("FUN_080ffd28");
int StarRecFile_Verify(int slot, void *data, int type, int type2, int size) __asm__("FUN_080fff84");

int StarRecFile_Verify(int slot, void *data, int type, int type2, int size)
{
    unsigned int magic;
    int sum;
    int check;
    int ndims;
    int total;
    int n;
    int count;
    int i;
    int j;
    int t;
    int unit;
    int width;
    unsigned int *words;
    void *base;
    unsigned char *bytes;
    unsigned char **rows;
    struct StarRecFile *file;

    if (read_i4(slot, &magic) != 1)
        return 1;
    if ((magic & 0xffffff00) != 0x0a0d0a00)
        return 7;
    if (magic != 0x0a0d0a00)
        return 4;
    if (read_i4(slot, &sum) != 1)
        return 1;
    check = 0;
    rows = data;
    base = data;
    ndims = 0;
    for (i = 0; i < 3; i++) {
        int used;

        if (StarRecFile_slots[slot]->dims[i] == 0)
            used = 0;
        else
            used = 1;
        ndims += used;
    }
    if (data != 0) {
        t = StarRecFile_slots[slot]->type;
        if (type != t && type2 != t) {
            StarRecFile_Close(slot);
            return 8;
        }
        total = 0;
        for (i = 0; i < 3; i++)
            total += StarRecFile_slots[slot]->dims[i];
        unit = size;
        if (t != 11)
            unit = StarRecFile_GetTypeSize(t);
        if (unit == 0) {
            StarRecFile_Close(slot);
            return 8;
        }
        file = StarRecFile_slots[slot];
        if (total != file->size / unit) {
            StarRecFile_Close(slot);
            return 7;
        }
        if (ndims == 1) {
            n = file->size;
            words = base;
            for (i = n >> 2; i > 0; i--) {
                unsigned int w = *words++;

                check += w & 0xff;
                check += (w & 0xff00) >> 8;
                check += (w & 0xff0000) >> 16;
                check += (w & 0xff000000) >> 24;
            }
            bytes = (unsigned char *)base + n;
            for (i = 0; bytes--, i < n % 4; i++)
                check += *bytes;
            if (check != sum)
                return 3;
            return 0;
        }
        if (ndims != 2)
            return 4;
        count = file->dims[0];
        unit = StarRecFile_GetTypeSize(file->type);
        if (unit == 0) {
            StarRecFile_Close(slot);
            return 8;
        }
        width = file->dims[1] * unit;
        for (i = 0; i < count; i++) {
            for (j = 0; j < width; j++)
                check += rows[i][j];
        }
        if (check != sum)
            return 3;
    }
    return 0;
}
