/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GapEntry {
    void *data;
    int flags[12];
};

struct BssGap {
    void *owner;
    int pad[8];
    struct GapEntry *entries;
    int numEntries;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

int BssGap_FindName(const char *s) __asm__("FUN_081b1b78");

void *BssGap_NextEntry(int *iter, const char *name) __asm__("FUN_081b1bbc");

void *BssGap_NextEntry(int *iter, const char *name)
{
    void *ret = 0;
    int idx = BssGap_FindName(name);

    if (idx >= 0 && *iter >= 0) {
        while (*iter < bssgap.numEntries) {
            if (bssgap.entries[*iter].flags[idx] == 1) {
                ret = bssgap.entries[*iter].data;
                __asm__ volatile ("" : : "r" (*iter));
                (*iter)++;
                break;
            }
            (*iter)++;
        }
    }
    return ret;
}
