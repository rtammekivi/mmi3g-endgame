char *rleDecode(const char *src, char *dst, int size, int *len) __asm__("FUN_0805aa40");

char *rleDecode(const char *src, char *dst, int size)
{
    return rleDecode(src, dst, size, 0);
}
