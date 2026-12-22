/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int Matrix_Unpack(const int *packed, int *matrix, int n) __asm__("FUN_080cc1c4");

int Matrix_Unpack(const int *packed, int *matrix, int n)
{
    int *row = matrix;
    int *q;
    int i;
    int j;
    int v;

    for (i = 0; i < n; i++) {
        q = matrix + i;
        for (j = 0; j < i; j++) {
            v = *packed++;
            row[j] = v;
            *q = v;
            q += n;
        }
        row[i] = *packed++ * 2;
        row += n;
    }
    return 0;
}
