/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct u16map {
    unsigned short key;
    short value;
};

int Map16_Find(unsigned int key, const struct u16map *t, unsigned short n) __asm__("FUN_080ab768");

int Map16_Find(unsigned int key, const struct u16map *t, unsigned short n)
{
    unsigned int lo = 0;
    unsigned int hi;
    unsigned int mid;
    register int busy __asm__ ("r8");

    if (n == 0)
        return -1;
    key &= 0xffff;
    __asm__ ("" : "=r" (busy));
    hi = (unsigned short)(n - 1);
    do {
        mid = (lo + hi) >> 1;
        if (t[mid].key > key)
            hi = mid;
        else if (t[mid].key < key)
            lo = mid;
        else
            return t[mid].value;
    } while ((int)(hi - lo) > 1);
    if (t[lo].key == key)
        return t[lo].value;
    if (({ __asm__ volatile ("" : : "r" (busy)); t[hi].key; }) == key)
        return t[hi].value;
    return -1;
}
