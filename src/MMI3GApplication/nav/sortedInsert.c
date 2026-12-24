/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 memmove=0x0804929c */
void *memcpy(void *target, const void *source, unsigned size);
void *memmove(void *target, const void *source, unsigned size);

extern const char g_sortedListFile[] __asm__("s_09a1e0fc");

void assertFailed(const char *condition, const char *file, int line) __asm__("FUN_08e8ba78");

typedef int (*CompareFunction)(const void *left, const void *right);

unsigned insertSorted(const void *element, char *list, unsigned amount, unsigned capacity, int size,
                      CompareFunction compare) __asm__("FUN_09389040");

unsigned insertSorted(const void *element, char *list, unsigned amount, unsigned capacity, int size,
                      CompareFunction compare)
{
    if (!capacity)
        assertFailed(0, g_sortedListFile, 45);
    if (amount > capacity)
        assertFailed(0, g_sortedListFile, 50);
    if (!amount) {
        memcpy(list, element, size);
        return 1;
    }
    unsigned left = amount;
    char *first = list;
    char *end = list + amount * size;
    char *middle;
    int length;
    do {
        unsigned half = left >> 1;
        middle = first + size * half;
        if (compare(middle, element) > 0) {
            left = half;
        } else {
            left -= half;
            first = middle + size;
            if (--left == 0) {
                length = end - first;
                if (amount == capacity) {
                    if (!length)
                        return amount;
                    amount--;
                    length -= size;
                }
                if (length > 0)
                    memmove(first + size, first, length);
                memcpy(first, element, size);
                return amount + 1;
            }
        }
    } while (left);
    length = end - middle;
    if (amount == capacity) {
        amount--;
        length -= size;
    }
    if (length > 0)
        memmove(middle + size, middle, length);
    memcpy(middle, element, size);
    return amount + 1;
}
