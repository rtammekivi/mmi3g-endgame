extern void pool_free(void *a, void *b);

void free_all(void *a, int n, void **arr)
{
    int i;

    if (arr != 0) {
        for (i = 0; i < n; i++)
            pool_free(a, arr[i]);
        pool_free(a, arr);
    }
}
