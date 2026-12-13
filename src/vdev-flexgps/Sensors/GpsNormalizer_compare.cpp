namespace Sensors {

int compareDesc(const void *a, const void *b) __asm__("FUN_080541a0");

int compareDesc(const void *a, const void *b)
{
    if (a == 0 || b == 0)
        return 0;
    return *(const int *)b - *(const int *)a;
}

}
