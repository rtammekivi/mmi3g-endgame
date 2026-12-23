/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

extern char s_0817a26c[], s_0817a270[];
extern void *LexFile_first __asm__("d_0817fe20");

char *Files_MakeFileName(const char *dir, const char *name);
int uio_open(const char *path, char *buf, int size, int mode, int flags);
int check_uio_old_uio(int slot, const char *path, int old);
void closefile(int slot, const char *a, const char *b, int c);
int read_i4(int slot, void *data);
int read_ni1(int slot, void *data, int count);
int StarRec_PAL_strcmp(const char *a, const char *b);
int LexFile_Open(const char *name, struct LexLayer *layer, const char *dir, int old, int nwidths) __asm__("FUN_08106280");

static __inline__ unsigned short readHeader(struct LexTab *tab, int slot)
{
    int pos = 32;
    int sum;
    int n;
    int i;
    int left;
    int word;

    if (read_ni1(slot, &tab->f0[0], 4) != 4)
        return 20741;
    if (StarRec_PAL_strcmp((char *)&tab->f0[0], s_0817a26c) != 0)
        return 20746;
    if (read_i4(slot, &tab->f0[1]) != 1)
        return 20741;
    sum = tab->f0[1] & 0xffff;
    if (read_i4(slot, &tab->f0[2]) != 1)
        return 20741;
    sum = (sum + tab->f0[2]) & 0xffff;
    if (read_i4(slot, &tab->f0[3]) != 1)
        return 20741;
    sum = (sum + tab->f0[3]) & 0xffff;
    if (read_i4(slot, &tab->f0[4]) != 1)
        return 20741;
    sum = (sum + tab->f0[4]) & 0xffff;
    if (read_i4(slot, &tab->f0[5]) != 1)
        return 20741;
    sum = (sum + tab->f0[5]) & 0xffff;
    if (read_i4(slot, &tab->f0[7]) != 1)
        return 20741;
    if (read_i4(slot, &tab->f0[6]) != 1)
        return 20741;
    sum = (sum + tab->f0[6]) & 0xffff;
    if (read_i4(slot, &tab->f0[8]) != 1)
        return 20741;
    sum = (sum + tab->f0[8]) & 0xffff;
    tab->f52 = 0;
    tab->f60 = 0;
    tab->f64 = 0;
    tab->f44 = 0;
    tab->f48 = 0;
    tab->f68 = 0;
    tab->f56 = 0;
    if (tab->f0[2] == 4) {
        if (read_i4(slot, &tab->f44) != 1)
            return 20741;
        pos += 4;
        sum = (sum + tab->f44) & 0xffff;
        tab->f48 = tab->f44 + 2;
        if (read_i4(slot, &tab->f52) != 1)
            return 20741;
        pos += 4;
        sum = (sum + tab->f52) & 0xffff;
        tab->f56 = internStarRec_PAL_malloc(tab->f52);
        if (tab->f56 == 0)
            return 20752;
        n = read_ni1(slot, tab->f56, tab->f52);
        if (tab->f52 != n)
            return 20741;
        pos += n;
        for (i = 0; i < tab->f52; i++)
            sum = (sum + ((unsigned char *)tab->f56)[i]) & 0xffff;
        if (read_i4(slot, &tab->f60) != 1)
            return 20741;
        pos += 4;
        sum = (sum + tab->f60) & 0xffff;
        if (read_i4(slot, &tab->f64) != 1)
            return 20741;
        pos += 4;
        sum = (sum + tab->f64) & 0xffff;
        tab->f68 = internStarRec_PAL_malloc(tab->f64);
        if (tab->f68 == 0)
            return 20752;
        n = read_ni1(slot, tab->f68, tab->f64);
        if (tab->f64 != n)
            return 20741;
        pos += n;
        for (i = 0; i < tab->f64; i++)
            sum = (sum + ((unsigned char *)tab->f68)[i]) & 0xffff;
    } else if (tab->f0[2] == 3) {
    } else if (tab->f0[2] == 2) {
    } else if (tab->f0[2] == 1) {
    } else {
        return 20869;
    }
    left = tab->f0[1] - pos;
    if (left < 0 || (left & 3) != 0)
        return 20749;
    while (left != 0) {
        if (read_i4(slot, &word) != 4)
            return 20741;
        left -= 4;
        sum += word;
        sum &= 0xffff;
    }
    tab->f0[7] = (tab->f0[7] - sum) & 0xffff;
    return 0;
}

static __inline__ unsigned short readData(int slot, struct LexTab *tab)
{
    unsigned short err;
    int sum = 0;
    int indexSize = tab->f0[8] * 4;
    int dataSize = tab->f0[5] - tab->f0[1] - indexSize;
    int i;

    tab->f40 = 0;
    tab->f36 = 0;
    tab->f36 = internStarRec_PAL_malloc(indexSize);
    tab->f40 = internStarRec_PAL_malloc(dataSize);
    if (tab->f36 == 0 || tab->f40 == 0) {
        err = 20752;
        goto fail;
    }
    if (indexSize != read_ni1(slot, tab->f36, indexSize)) {
        err = 20741;
        goto fail;
    }
    if (dataSize != read_ni1(slot, tab->f40, dataSize)) {
        err = 20741;
        goto fail;
    }
    for (i = 0; i < indexSize; i++)
        sum = (sum + ((unsigned char *)tab->f36)[i]) & 0xffff;
    for (i = 0; i < dataSize; i++)
        sum = (sum + ((unsigned char *)tab->f40)[i]) & 0xffff;
    if (sum != tab->f0[7]) {
        err = 20868;
        goto fail;
    }
    return 0;
fail:
    LexTab_Free(tab);
    return err;
}

int LexFile_Open(const char *name, struct LexLayer *layer, const char *dir, int old, int nwidths)
{
    struct LexTab tab;
    char buf[100];
    char *path;
    struct LexFile *file;
    int found = 0;
    int slot;
    unsigned short err;

    tab.f56 = 0;
    tab.f68 = 0;
    tab.f36 = 0;
    tab.f40 = 0;
    if (*name == 0) {
        layer->file = 0;
        return 0;
    }
    path = Files_MakeFileName(dir, name);
    if (path == 0)
        return 20752;
    slot = uio_open(path, buf, 100, 2, 4);
    if (slot == -1) {
        err = 20742;
    } else {
        if (check_uio_old_uio(slot, path, old) != 0) {
            err = 20872;
            goto close;
        }
        err = readHeader(&tab, slot);
        if (err != 0)
            goto close;
        if (nwidths > 1 && tab.f0[2] <= 3) {
            err = 20877;
            goto close;
        }
        for (file = LexFile_first; file != 0; file = file->next) {
            if (StarRec_PAL_strcmp(name, file->data) == 0 && file->tab.f0[7] == tab.f0[7]
                && file->tab.f0[6] == tab.f0[6]) {
                layer->file = file;
                file->refs++;
                found = 1;
                goto close;
            }
        }
        err = readData(slot, &tab);
        if (err != 0)
            goto close;
        file = internStarRec_PAL_malloc(sizeof(*file));
        if (file == 0 || (file->data = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1)) == 0) {
            internStarRec_PAL_free(file);
            err = 20752;
            goto close;
        }
        file->refs = 1;
        file->tab = tab;
        StarRec_PAL_strcpy(file->data, name);
        layer->file = file;
        file->next = LexFile_first;
        LexFile_first = file;
close:
        closefile(slot, s_0817a270, s_0817a270, 0);
    }
    if (err != 0 || found != 0)
        LexTab_Free(&tab);
    internStarRec_PAL_free(path);
    return err;
}
