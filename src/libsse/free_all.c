extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");

void free_all(void *a, int n, void **arr)
{
    int i;

    if (arr != 0) {
        for (i = 0; i < n; i++)
            fn_27180(a, arr[i]);
        fn_27180(a, arr);
    }
}
