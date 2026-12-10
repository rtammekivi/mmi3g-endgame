extern int src_query(void *h, void *a, int b, int *out) __asm__("FUN_00024598");

void StarRec_SRC_Write_getData(void *h, void *a, int b, int *out)
{
    int n = 0;

    src_query(h, a, b, &n);
    *out = n;
}
