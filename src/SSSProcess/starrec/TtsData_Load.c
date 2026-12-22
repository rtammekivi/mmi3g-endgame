/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
int IntLog2(int value) __asm__("FUN_0810e410");
void *internStarRec_PAL_realloc(void *p, unsigned int size);

struct CodeHeader {
    int nmeans;
    int f4;
    int ncovs;
    int noffsets;
    int nconsts;
    int f20[4];
    short *means;
    void *covs;
    short *offsets;
    void *consts;
    int scales[4];
};

struct CodeBook {
    int ncodes;
    int f4;
    int dim;
    int f12[17];
    int count;
    short *means;
    short **rows;
    void *covs;
    short *low;
    short *high;
    void *consts;
    int shifts[4];
};

int TtsData_Load(struct CodeHeader *header, struct CodeBook *book) __asm__("FUN_080cbf34");

int TtsData_Load(struct CodeHeader *header, struct CodeBook *book)
{
    int ncodes = book->ncodes;
    int size = ncodes * book->dim;
    int count = header->nmeans / size;
    int n;
    int i;
    short **rows;

    if (header->nmeans != count * size)
        return 10371;
    if (header->ncovs != count * (count + 1) / 2 * ncodes)
        return 10371;
    if (header->noffsets != (n = header->noffsets / size) * size || n != 2)
        return 10371;
    if (header->nconsts != (count + 1) * ncodes)
        return 10371;
    rows = internStarRec_PAL_realloc(book->rows, count * sizeof(short *));
    if (rows == 0)
        return 43024;
    book->count = count;
    book->means = header->means;
    book->rows = rows;
    book->covs = header->covs;
    book->low = header->offsets;
    book->high = header->offsets + size;
    book->consts = header->consts;
    for (i = 0; i < count; i++)
        rows[i] = (short *)((char *)book->means + i * size);
    book->shifts[0] = IntLog2(header->scales[0]);
    book->shifts[1] = IntLog2(header->scales[1]);
    book->shifts[2] = IntLog2(header->scales[2]);
    book->shifts[3] = IntLog2(header->scales[3]);
    return 0;
}
