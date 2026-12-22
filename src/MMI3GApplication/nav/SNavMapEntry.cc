/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12SNavMapEntryC1ERKS_=0x08d66f56 */
struct SNavMapEntry {
    SNavMapEntry(const SNavMapEntry &other);
    int operator==(const SNavMapEntry &other) const __asm__("FUN_08d66fa4");

    int m_data[3];
};

int isEqual(const SNavMapEntry *a, const SNavMapEntry *b, int count) __asm__("FUN_08166b84");

int isEqual(const SNavMapEntry *a, const SNavMapEntry *b, int count)
{
    int result = a == b;
    if (!result) {
        int isValid = a && b;
        if (isValid) {
            if (count >= 0) {
                result = 1;
                while (count-- > 0 && result) {
                    SNavMapEntry entry(a[count]);
                    if ((entry == b[count]) != 1)
                        result = 0;
                }
            }
        }
    }
    return result;
}
