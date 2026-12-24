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
    int handle;
};

extern const char s_0815e95c[];

int StarRec_PAL_memcmp(const void *a, const void *b, unsigned int size);
int DsrF_SetData(int handle, int kind, void *data, short count) __asm__("FUN_080ad950");
int Pdb_Read(struct Pdb *pdb, char *in, unsigned int size) __asm__("FUN_080a4c74");

int Pdb_Read(struct Pdb *pdb, char *in, unsigned int size)
{
    int n;
    unsigned int pos;
    unsigned int end;
    unsigned int head;
    int kind;
    int width;
    short type;
    short count;
    short *entry;

    if (pdb == 0)
        return 1;
    if (in == 0)
        return 2;
    if (pdb->handle < 0)
        return 4;
    head = 8;
    if (size < head || StarRec_PAL_memcmp(in, s_0815e95c, 7) != 0)
        return 2;
    n = in[7];
    entry = (short *)(in + head);
    pos = n * 4 + head;
    for (; n != 0; n--) {
        type = *entry++;
        count = *entry++;
        switch (type) {
        case 1:
            kind = 1;
            width = 2;
            break;
        case 2:
            kind = 2;
            width = 4;
            break;
        case 4:
            kind = 4;
            width = 4;
            break;
        case 5:
            kind = 5;
            width = 4;
            break;
        default:
            return 4;
        }
        end = pos + count * width;
        if (end > size)
            return 2;
        if (DsrF_SetData(pdb->handle, kind, in + pos, count) != 0)
            return 4;
        pos = end;
    }
    return 0;
}
