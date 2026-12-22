/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

class CHydraPool {
public:
    void construct(int size) __asm__("FUN_08cad804");
    void destroy() __asm__("FUN_08cad8dc");
};

class CHydraRegistry {
public:
    void construct() __asm__("FUN_08cb7788");
    void destroy() __asm__("FUN_08cb77c4");
};

class CHydraSettings {
public:
    void construct() __asm__("FUN_08cdcff8");
    void destroy() __asm__("FUN_08cdd0b0");
};

class CHeapSingleFileJob {
public:
    void construct(int jobs, int reserve) __asm__("FUN_08cc45bc");
    void destroy() __asm__("FUN_08cc4758");
};

class CXacFileJob {
public:
    void construct(int jobs, int reserve) __asm__("FUN_08cf507c");
    void destroy() __asm__("FUN_08cf5240");
};

extern CHydraPool hydraPool __asm__("d_09d0af6c");
extern CHydraRegistry hydraRegistry __asm__("d_09d0afa8");
extern CHydraSettings hydraSettings __asm__("d_09d0b28c");
extern CHeapSingleFileJob heapSingleFileJob __asm__("d_09d0b004");
extern CXacFileJob xacFileJob __asm__("d_09d0b40c");

void staticInitHydraPool(int initialize, int priority) __asm__("FUN_08c96250");

void staticInitHydraPool(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        hydraPool.construct(10);
    if (int now = priority == 0xffff && initialize == 0)
        hydraPool.destroy();
}

void staticInitHydraRegistry(int initialize, int priority) __asm__("FUN_08cb86d8");

void staticInitHydraRegistry(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        hydraRegistry.construct();
    if (int now = priority == 0xffff && initialize == 0)
        hydraRegistry.destroy();
}

void staticInitHydraSettings(int initialize, int priority) __asm__("FUN_08cdd384");

void staticInitHydraSettings(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        hydraSettings.construct();
    if (int now = priority == 0xffff && initialize == 0)
        hydraSettings.destroy();
}

void staticInitHeapSingleFileJob(int initialize, int priority) __asm__("FUN_08cc4778");

void staticInitHeapSingleFileJob(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        heapSingleFileJob.construct(20, 10);
    if (int now = priority == 0xffff && initialize == 0)
        heapSingleFileJob.destroy();
}

void staticInitXacFileJob(int initialize, int priority) __asm__("FUN_08cf5260");

void staticInitXacFileJob(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        xacFileJob.construct(20, 10);
    if (int now = priority == 0xffff && initialize == 0)
        xacFileJob.destroy();
}
