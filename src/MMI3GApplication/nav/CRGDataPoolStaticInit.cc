/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CRGDataPoolC1Ev=0x082f1968 */

class CRGDataPool {
public:
    void *operator new(unsigned size, void *place) throw() __asm__("FUN_082a4628");

    CRGDataPool();

    int m_data[38];
};

class CRGDataPoolLock {
public:
    void construct() __asm__("FUN_082bf6dc");
    void destroy() __asm__("FUN_082bf6a4");
};

class CRGDataPoolEntries {
public:
    void construct() __asm__("FUN_082bedc0");
    void destroy() __asm__("FUN_082a45f8");
};

extern int dataPoolStorage[38] __asm__("d_09cb3ec0");
extern CRGDataPool *dataPool __asm__("d_09cb3f58");
extern CRGDataPoolLock dataPoolLock __asm__("d_09cb3e08");
extern CRGDataPoolEntries dataPoolEntries __asm__("d_09cb05dc");

void staticInitCRGDataPool(int initialize, int priority) __asm__("FUN_082ab7ec");

void staticInitCRGDataPool(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        dataPool = new (dataPoolStorage) CRGDataPool;
    if (int now = priority == 0xffff && initialize == 1)
        dataPoolLock.construct();
    if (int now = priority == 0xffff && initialize == 1)
        dataPoolEntries.construct();
    if (int now = priority == 0xffff && initialize == 0)
        dataPoolEntries.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        dataPoolLock.destroy();
}
