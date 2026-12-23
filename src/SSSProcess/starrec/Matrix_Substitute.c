/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int Matrix_Substitute(int *matrix, int *diag, int *out, const int *in, int n) __asm__("FUN_080cc328");

int Matrix_Substitute(int *matrix, int *diag, int *out, const int *in, int n)
{
    int *row = matrix;
    int i;
    int k;
    int v;

    for (i = 0; i < n; i++, row += n) {
        v = in[i];
        for (k = 0; k < i; k++)
            v -= out[k] * row[k];
        out[i] = v >= 0 ? (v + diag[i] / 2) / diag[i] : (v - diag[i] / 2) / diag[i];
    }
    for (i = n - 1; i >= 0; i--) {
        v = out[i];
        row = matrix + i * n + n + i;
        for (k = i + 1; k < n; k++) {
            v -= *row * out[k];
            row += n;
        }
        out[i] = v >= 0 ? (v + diag[i] / 2) / diag[i] : (v - diag[i] / 2) / diag[i];
    }
    return 0;
}
