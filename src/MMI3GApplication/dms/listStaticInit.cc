/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CHBVariantAllocator;

struct CHBVariantTable {
    void construct(CHBVariantAllocator *allocator) __asm__("FUN_083272a0");
    void destroy() __asm__("FUN_08327350");
};

struct CHBVariantMap {
    void construct(CHBVariantAllocator *allocator) __asm__("FUN_08327b54");
    void destroy() __asm__("FUN_08327c14");
};

struct CHBVariantList {
    void construct(CHBVariantAllocator *allocator) __asm__("FUN_083286f0");
    void destroy() __asm__("FUN_0832878c");
};

CHBVariantAllocator *createTableAllocator(int references, int isShared) __asm__("FUN_083276b8");
CHBVariantAllocator *createMapAllocator(int references, int isShared) __asm__("FUN_0833391c");
CHBVariantAllocator *createListAllocator(int references, int isShared) __asm__("FUN_08328088");

extern CHBVariantTable emptyTable __asm__("d_09cd8c58");
extern CHBVariantMap emptyMap __asm__("d_09cd8c5c");
extern CHBVariantList emptyList __asm__("d_09cd8c60");

void staticInitHBVariantTable(int initialize, int priority) __asm__("FUN_083276f8");
void staticInitHBVariantMap(int initialize, int priority) __asm__("FUN_08327e98");
void staticInitHBVariantList(int initialize, int priority) __asm__("FUN_083289f0");

void staticInitHBVariantTable(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        emptyTable.construct(createTableAllocator(1, 1));
    if (int now = priority == 0xffff && initialize == 0)
        emptyTable.destroy();
}

void staticInitHBVariantMap(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        emptyMap.construct(createMapAllocator(1, 1));
    if (int now = priority == 0xffff && initialize == 0)
        emptyMap.destroy();
}

void staticInitHBVariantList(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        emptyList.construct(createListAllocator(1, 1));
    if (int now = priority == 0xffff && initialize == 0)
        emptyList.destroy();
}
