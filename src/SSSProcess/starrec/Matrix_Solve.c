/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int Matrix_Unpack(const int *packed, int *matrix, int n) __asm__("FUN_080cc1c4");
int Matrix_Cholesky(int *matrix, int *diag, int n) __asm__("FUN_080cc228");
int Matrix_Substitute(int *matrix, int *diag, const int *in, int *out, int n) __asm__("FUN_080cc328");
int Matrix_Solve(const int *packed, int *out, const int *in, int factored, int n, int *matrix,
                 int *diag) __asm__("FUN_080cc468");

int Matrix_Solve(const int *packed, int *out, const int *in, int factored, int n, int *matrix, int *diag)
{
    if (factored == 0) {
        if (Matrix_Unpack(packed, matrix, n) != 0)
            return 10371;
        if (Matrix_Cholesky(matrix, diag, n) != 0)
            return 10371;
    }
    Matrix_Substitute(matrix, diag, in, out, n);
    return 0;
}
