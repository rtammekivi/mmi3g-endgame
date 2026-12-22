/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
int compareThreadIds(const void *a, const void *b) __asm__("FUN_0806c7f0");

int compareThreadIds(const void *a, const void *b)
{
    const unsigned short *first = (const unsigned short *)a;
    const unsigned short *second = (const unsigned short *)b;
    int result = 0;
    int hasFirst = first != 0;
    int hasSecond = second != 0;
    if (hasFirst & hasSecond) {
        if (*first < *second)
            result = -1;
        else if (*first > *second)
            result = 1;
    }
    return result;
}
