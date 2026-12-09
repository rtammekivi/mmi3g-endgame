extern int g_count __asm__("d_0003b270");
extern int g_table[] __asm__("d_0003b274");

int index_get(unsigned char idx, int *out)
{
    int ret = 0;

    if (idx < g_count) {
        *out = g_table[idx];
        ret = 1;
    }
    return ret;
}
