/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int Matrix_Cholesky(int *matrix, int *diag, int n) __asm__("FUN_080cc228");

int Matrix_Cholesky(int *matrix, int *diag, int n)
{
    int *row = matrix;
    int *other;
    int i;
    int j;
    int k;
    int v;
    int d;

    for (i = 0; i < n; i++, row += n) {
        v = row[i];
        for (k = 0; k < i; k++)
            v -= row[k] * row[k];
        if (v <= 0)
            return 10369;
        d = IntSqrt(v);
        row[i] = d;
        diag[i] = d;
        other = row + n;
        for (j = i + 1; j < n; j++, other += n) {
            v = row[j];
            for (k = 0; k < i; k++)
                v -= row[k] * other[k];
            other[i] = v >= 0 ? (v + d / 2) / d : (v - d / 2) / d;
        }
    }
    return 0;
}
