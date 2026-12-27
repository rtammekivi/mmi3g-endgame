/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct StarRecFile {
    unsigned int magic;
    int length;
    void *buf;
    int f12;
    int type;
    int f20[2];
    int dims[3];
    int size;
    int sum;
};

struct StarRecInfo {
    int length;
    void *text;
    int f8;
    int type;
    int f16[2];
    int dims[3];
};

extern struct StarRecFile *StarRecFile_slots[] __asm__("d_081809c8");

int read_i4(int slot, void *data);
int read_ni1(int slot, void *data, int count);
int StarRecFile_Check(int slot, int open) __asm__("FUN_080ffd68");
int StarRecFile_Open(int slot, struct StarRecInfo *info) __asm__("FUN_080ffda0");

int StarRecFile_Open(int slot, struct StarRecInfo *info)
{
    unsigned int magic;
    int size;
    int sum;
    int check;
    unsigned char *text;
    int ret;
    int i;
    int headerSize = sizeof(struct StarRecInfo);
    unsigned char *bytes;
    int n;

    ret = StarRecFile_Check(slot, 0);
    if (ret != 0)
        return ret;
    StarRecFile_slots[slot] = 0;
    if (read_i4(slot, &magic) != 1)
        return 9;
    if ((magic & 0xffffff00) != 0x0a0d0a00)
        return 7;
    if (magic == 0x0a0d0a00) {
        if (read_ni4(slot, info, 9) != 9)
            return 1;
        if (read_i4(slot, &size) != 1)
            return 1;
        if (read_i4(slot, &sum) != 1)
            return 1;
        StarRecFile_slots[slot] = internStarRec_PAL_calloc(1, sizeof(struct StarRecFile));
        if (StarRecFile_slots[slot] == 0)
            return 6;
        text = internStarRec_PAL_calloc(info->length, 1);
        if (text == 0) {
            STARREC_FREE(StarRecFile_slots[slot]);
            return 1;
        }
        if (read_ni1(slot, text, info->length) != info->length) {
            STARREC_FREE(text);
            STARREC_FREE(StarRecFile_slots[slot]);
            return 1;
        }
        check = magic + size;
        bytes = (unsigned char *)info;
        i = 0;
        do {
            check += bytes[i++];
        } while (i < headerSize);
        n = info->length;
        for (i = 0, bytes = text; i < n; i++)
            check += bytes[i];
        if (check != sum) {
            STARREC_FREE(text);
            STARREC_FREE(StarRecFile_slots[slot]);
            return 3;
        }
        info->text = text;
        StarRecFile_slots[slot]->buf = text;
        StarRecFile_slots[slot]->magic = magic;
        StarRecFile_slots[slot]->size = size;
        StarRecFile_slots[slot]->sum = check;
        StarRecFile_slots[slot]->length = info->length;
        StarRecFile_slots[slot]->f12 = info->f8;
        StarRecFile_slots[slot]->type = info->type;
        StarRecFile_slots[slot]->f20[0] = info->f16[0];
        StarRecFile_slots[slot]->f20[1] = info->f16[1];
        for (i = 0; i < 3; i++)
            StarRecFile_slots[slot]->dims[i] = info->dims[i];
        return 0;
    }
    STARREC_FREE(info->text);
    STARREC_FREE(StarRecFile_slots[slot]);
    return 4;
}
