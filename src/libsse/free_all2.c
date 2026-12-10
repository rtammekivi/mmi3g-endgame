extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");

void free_all2(void *a, int n, int m, void ***arr)
{
    int i, j;

    if (arr != 0) {
        for (i = 0; i < n; i++)
            if (arr[i] != 0) {
                for (j = 0; j < m; j++)
                    fn_27180(a, arr[i][j]);
                fn_27180(a, arr[i]);
            }
        fn_27180(a, arr);
    }
}
