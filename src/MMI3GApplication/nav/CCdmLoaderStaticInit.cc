/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CBlockAllocator;
class CNodeAllocator;
class CPageAllocator;

void constructPageAllocator(CPageAllocator *allocator) __asm__("FUN_08237338");
void constructBlockAllocator(CBlockAllocator *allocator) __asm__("FUN_082372b8");
void constructNodeAllocator(CNodeAllocator *allocator) __asm__("FUN_082372dc");
void destroyNodeAllocator(CNodeAllocator *allocator) __asm__("FUN_08237c8c");
void destroyBlockAllocator(CBlockAllocator *allocator) __asm__("FUN_08237cd8");

extern CPageAllocator pageAllocator __asm__("d_09bdeb7c");
extern CBlockAllocator blockAllocator __asm__("d_09bdeb60");
extern CNodeAllocator nodeAllocator __asm__("d_09bdeb44");

void staticInitCdmLoader(int initialize, int priority) __asm__("FUN_08237d24");

void staticInitCdmLoader(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructPageAllocator(&pageAllocator);
    if (int now = priority == 0xffff && initialize == 1)
        constructBlockAllocator(&blockAllocator);
    if (int now = priority == 0xffff && initialize == 1)
        constructNodeAllocator(&nodeAllocator);
    if (int now = priority == 0xffff && initialize == 0)
        destroyNodeAllocator(&nodeAllocator);
    if (int now = priority == 0xffff && initialize == 0)
        destroyBlockAllocator(&blockAllocator);
}
