/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
struct SKeyEntry {
    long long m_key;
    int m_values[3];
};

int compareKeys(const void *context, const SKeyEntry &entry, const long long &key) __asm__("FUN_08921a0c");
int lowerBound(const SKeyEntry *entries, int count, const long long &key, const void *context) __asm__("FUN_08921a38");

int lowerBound(const SKeyEntry *entries, int count, const long long &key, const void *context)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int size = half;
        if (compareKeys(context, entries[first + half], key) > 0) {
            size++;
            first += size;
            size = count - size;
        }
        count = size;
    }
    return first;
}
