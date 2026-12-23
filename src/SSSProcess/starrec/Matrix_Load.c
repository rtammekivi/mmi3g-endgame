/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct MatrixSet {
    int nvectors;
    int nmatrices;
    int size;
    int block;
    int f16[7];
    short *vectors;
    int f48[2];
    short *shared;
    signed char *matrices;
    int f64[2];
    int *index;
};

int Matrix_Load(const struct MatrixSet *set, int no, int previous, int *same, int *vector, int *matrix)
    __asm__("FUN_080cc4d8");

int Matrix_Load(const struct MatrixSet *set, int no, int previous, int *same, int *vector, int *matrix)
{
    int block = set->block;
    int pos = 0;
    int offset = 0;
    int n;
    int b;
    int size = set->size;
    int i = 0;
    int nblocks = (size + block - 1) / block;
    int nmatrices = set->nmatrices;
    int nvectors = set->nvectors;
    int j;
    int index;

    *same = 0;
    if (nmatrices < nvectors) {
        for (b = 0; b < nblocks; b++) {
            const short *p = set->vectors + pos * nvectors;

            if (pos + block > size)
                block = size - pos;
            p += block * no;
            pos += block;
            for (i = 0; i < block; i++)
                vector[i] = -*p++;
            vector += block;
        }
        index = set->index[no];
        if (previous >= 0)
            *same = index == set->index[previous];
        if (*same != 0)
            return 0;
        block = set->block;
        pos = 0;
        offset = 0;
        for (b = 0; b < nblocks; b++) {
            const signed char *q = set->matrices + offset * nmatrices;

            if (pos + block > size)
                block = size - pos;
            pos += block;
            n = pos * (pos + 1) / 2 - offset;
            q += n * index;
            offset += n;
            for (i = 0; i < n; i++)
                matrix[i] = q[i];
            matrix += n;
        }
    } else {
        for (b = 0; b < nblocks; b++) {
            const short *p = set->shared + (offset + pos) * nmatrices;

            if (pos + block > size)
                block = size - pos;
            pos += block;
            n = pos * (pos + 1) / 2 - offset;
            offset += n;
            p += (n + block) * no;
            for (; i < pos; i++) {
                *vector++ = -*p++;
                for (j = 0; j <= i; j++)
                    *matrix++ = *p++;
            }
        }
    }
    return 0;
}
