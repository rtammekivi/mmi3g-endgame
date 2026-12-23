/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct PdbText {
    int f0[2];
    const void **data;
};

struct Pdb {
    union {
        unsigned short counts[16];
        int ints[8];
    } u;
    int nentries;
    int f36;
    void *source;
    struct PdbText *text;
};

struct PdbData {
    int f0;
    int f4;
    int f8;
    int f12;
    short f16[8];
};

struct PdbEntry {
    short type;
    short count;
};

struct PdbHeader {
    char magic[7];
    char nentries;
    struct PdbEntry entries[1];
};

extern const char s_0815e95c[];

void *StarRec_PAL_memcpy(void *dest, const void *src, unsigned int size);
int sseGetData(void *source, int type, int offset, int *size, void *data);
int Pdb_Write(struct Pdb *pdb, char *out) __asm__("FUN_080a4b40");

int Pdb_Write(struct Pdb *pdb, char *out)
{
    struct PdbData data;
    int size;
    int i;
    int pos;
    int len;
    const void *src;
    short *entry;

    if (pdb == 0)
        return 1;
    if (out == 0)
        return 2;
    if (pdb->source == 0 || pdb->text == 0)
        return 4;
    if (pdb->u.ints[1] != 0 || pdb->u.ints[2] != 0) {
        size = 32;
        if (sseGetData(pdb->source, 1, 0, &size, &data) != 0)
            return 4;
    }
    StarRec_PAL_memcpy(out, s_0815e95c, 7);
    out[7] = pdb->nentries;
    pos = pdb->nentries * 4 + 8;
    entry = (short *)(out + 8);
    for (i = 0; i < 16; i++) {
        if (pdb->u.counts[i] != 0) {
            *entry++ = i;
            *entry++ = pdb->u.counts[i];
            if (i == 1) {
                len = pdb->u.counts[1] * 2;
                src = *pdb->text->data;
            } else if (i == 2) {
                len = pdb->u.counts[2] * 4;
                src = &data.f12;
            } else if (i == 3) {
                len = pdb->u.counts[3] * 2;
                src = data.f16;
            } else if (i == 4) {
                len = pdb->u.counts[4] * 4;
                src = &data.f4;
            } else if (i == 5) {
                len = pdb->u.counts[5] * 4;
                src = &data.f8;
            } else {
                return 4;
            }
            StarRec_PAL_memcpy(out + pos, src, len);
            pos += len;
        }
    }
    return 0;
}
