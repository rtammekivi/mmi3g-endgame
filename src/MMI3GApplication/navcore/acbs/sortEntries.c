/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef void (*SwapEntries)(char *first, char *second, int size);
typedef int (*CompareEntries)(const void *first, const void *second);

typedef struct {
    int left;
    int right;
} SortRange;

enum { RangeAmount = 30 };

void sortEntries(char *entries, unsigned count, unsigned size, CompareEntries compare) __asm__("FUN_09388e40");
void swapBytes(char *first, char *second, int size) __asm__("FUN_09388da4");
void swapByte(char *first, char *second, int size) __asm__("FUN_09388dc2");
void swapShorts(char *first, char *second, int size) __asm__("FUN_09388dd8");
void swapShort(char *first, char *second, int size) __asm__("FUN_09388df6");
void swapWords(char *first, char *second, int size) __asm__("FUN_09388e0c");
void swapWord(char *first, char *second, int size) __asm__("FUN_09388e2a");

void sortEntries(char *entries, unsigned count, unsigned size, CompareEntries compare)
{
    SortRange ranges[RangeAmount];
    int middle;
    int low;
    int high;
    char *lowEntry;
    char *highEntry;
    char *pivot;
    SortRange *range = ranges;
    SwapEntries swap;
    int left;
    int right;
    SortRange *limit = ranges + RangeAmount;

    if (count < 2 || size == 0)
        return;
    if (size % 4 == 0 && (unsigned)entries % 4 == 0)
        swap = size == 4 ? swapWord : swapWords;
    else if ((size & 1) != 1 && ((unsigned)entries & 1) != 1)
        swap = size == 2 ? swapShort : swapShorts;
    else
        swap = size == 1 ? swapByte : swapBytes;
    left = 0;
    right = count - 1;
    for (;;) {
        low = left;
        high = right;
        middle = (left + right) / 2;
        lowEntry = entries + low * size;
        highEntry = entries + high * size;
        pivot = entries + middle * size;
        do {
            while (lowEntry != pivot && compare(lowEntry, pivot) < 0) {
                low++;
                lowEntry += size;
            }
            while (highEntry != pivot && compare(pivot, highEntry) < 0) {
                high--;
                highEntry -= size;
            }
            if (low > high)
                break;
            if (lowEntry != highEntry) {
                swap(lowEntry, highEntry, size);
                if (lowEntry == pivot)
                    pivot = highEntry;
                else if (highEntry == pivot)
                    pivot = lowEntry;
            }
            low++;
            high--;
            lowEntry += size;
            highEntry -= size;
        } while (low <= high);
        if (high - left < right - low) {
            if (low < right) {
                if (range >= limit)
                    return;
                range->left = low;
                range->right = right;
                range++;
            }
            right = high;
        } else {
            if (left < high) {
                if (range >= limit)
                    return;
                range->left = left;
                range->right = high;
                range++;
            }
            left = low;
        }
        if (left >= right) {
            if (range <= ranges)
                return;
            range--;
            left = range->left;
            right = range->right;
        }
    }
}
