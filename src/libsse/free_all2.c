extern void pool_free(void *a, void *b);

void free_all2(void *a, int n, int m, void ***arr)
{
    int i, j;

    if (arr != 0) {
        for (i = 0; i < n; i++)
            if (arr[i] != 0) {
                for (j = 0; j < m; j++)
                    pool_free(a, arr[i][j]);
                pool_free(a, arr[i]);
            }
        pool_free(a, arr);
    }
}
