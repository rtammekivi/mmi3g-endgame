typedef struct {
    char p[16];
    int f16, f20, f24, dim[3], f40;
} Chan;

extern Chan *g_slots[] __attribute__((visibility("hidden")));
extern int mask_b(int);
extern int write_ni4(int, void *, int);

int write_checksum(const int h, void *data)
{
    int chk[2];
    const unsigned char *b;
    int sum, i, j, n = 0;

    chk[0] = 0x0a0d0a00;
    for (i = 0; i < 3; i++)
        if (g_slots[h]->dim[i] != 0)
            n++;
    sum = 0;
    b = data;
    if (n == 1) {
        const int len = g_slots[h]->f40;

        for (i = 0; i < len; i++)
            sum += b[i];
    } else if (n == 2) {
        const unsigned char *const *const rows = data;
        const int cnt = g_slots[h]->dim[0];
        const int m = mask_b(g_slots[h]->f16);
        int size;

        if (m == 0)
            return 8;
        size = g_slots[h]->dim[1] * m;
        for (i = 0; i < cnt; i++)
            for (j = 0; j < size; j++)
                sum += rows[i][j];
    } else
        return 4;
    chk[1] = sum;
    if (write_ni4(h, chk, 2) == 2)
        return 0;
    return 2;
}
