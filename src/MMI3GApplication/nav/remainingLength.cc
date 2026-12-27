/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */

struct SRouteEntry {
    int m_twid;
    int m_4;
    int m_remaining;
    char m_c[24];
};

extern int routeLength __asm__("d_09cafe58");
extern short solutionCount __asm__("d_09cafed4");
extern const SRouteEntry routeEntries[] __asm__("d_09caff1c");

int remainingLength(int twid) __asm__("FUN_0829d470");

static inline bool isBehind(int index, int count)
{
    return index >= count;
}

int remainingLength(int twid)
{
    int length = routeLength;
    for (short i = 0; !isBehind(i, solutionCount); i++) {
        const SRouteEntry *entry = &routeEntries[i];
        if (entry->m_twid == (twid & 0xffff7ffe)) {
            length = entry->m_remaining;
            break;
        }
    }
    return length;
}
