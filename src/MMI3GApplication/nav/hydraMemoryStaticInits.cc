/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

class CMemorySizeEntry {
public:
    void construct(const char *name) __asm__("FUN_080b63fc");
    void destroy() __asm__("FUN_080b6618");
};

class CPositionList {
public:
    void construct() __asm__("FUN_08c83c30");
    void destroy() __asm__("FUN_08c866bc");
};

extern CMemorySizeEntry referenceCounterSize __asm__("d_09a6c110");
extern const char nameOfReferenceCounterSize[] __asm__("s_093deffc");
extern CMemorySizeEntry jobSize __asm__("d_09a6c190");
extern const char nameOfJobSize[] __asm__("s_093df398");
extern CMemorySizeEntry qsortSize __asm__("d_09d0af84");
extern const char nameOfQsortSize[] __asm__("s_0981d27c");
extern CMemorySizeEntry heapSize __asm__("d_09a6c170");
extern const char nameOfHeapSize[] __asm__("s_093df228");
extern CMemorySizeEntry referencedMemorySize __asm__("d_09a6c150");
extern const char nameOfReferencedMemorySize[] __asm__("s_093df230");
extern CMemorySizeEntry registrationSize __asm__("d_09a6c130");
extern const char nameOfRegistrationSize[] __asm__("s_093df248");
extern CPositionList positionList __asm__("d_09d0af0c");
extern CMemorySizeEntry positionUpdateSize __asm__("d_09d0aeec");
extern const char nameOfPositionUpdateSize[] __asm__("s_09809cf8");

void staticInitObjectReferenceCounterSize(int initialize, int priority) __asm__("FUN_080b7540");

void staticInitObjectReferenceCounterSize(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        referenceCounterSize.construct(nameOfReferenceCounterSize);
    if (int now = priority == 0xffff && initialize == 0)
        referenceCounterSize.destroy();
}

void staticInitJobSize(int initialize, int priority) __asm__("FUN_080b8118");

void staticInitJobSize(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        jobSize.construct(nameOfJobSize);
    if (int now = priority == 0xffff && initialize == 0)
        jobSize.destroy();
}

void staticInitQSortSize(int initialize, int priority) __asm__("FUN_08cabd44");

void staticInitQSortSize(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        qsortSize.construct(nameOfQsortSize);
    if (int now = priority == 0xffff && initialize == 0)
        qsortSize.destroy();
}

void staticInitMemorySizes(int initialize, int priority) __asm__("FUN_080b7d50");

void staticInitMemorySizes(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        heapSize.construct(nameOfHeapSize);
    if (int now = priority == 0xffff && initialize == 1)
        referencedMemorySize.construct(nameOfReferencedMemorySize);
    if (int now = priority == 0xffff && initialize == 1)
        registrationSize.construct(nameOfRegistrationSize);
    if (int now = priority == 0xffff && initialize == 0)
        registrationSize.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        referencedMemorySize.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        heapSize.destroy();
}

void staticInitPositionUpdate(int initialize, int priority) __asm__("FUN_08c866dc");

void staticInitPositionUpdate(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        positionList.construct();
    if (int now = priority == 0xffff && initialize == 1)
        positionUpdateSize.construct(nameOfPositionUpdateSize);
    if (int now = priority == 0xffff && initialize == 0)
        positionUpdateSize.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        positionList.destroy();
}
