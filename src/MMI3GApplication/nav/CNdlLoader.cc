/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CNdlHeapC1EPcjii=0x080b76b4 _ZN8CNdlHeapC1Ejii=0x080b75d4 _ZN8CNdlHeapD1Ev=0x080b7730 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#include "CNavTrace.h"

extern const char s_heapReady[] __asm__("s_09425f78");

inline void *operator new(unsigned int, void *place)
{
    return place;
}

class CNdlHeap {
public:
    CNdlHeap(char *start, unsigned int size, int blockCount, int isShared);
    CNdlHeap(unsigned int size, int blockCount, int isShared);
    ~CNdlHeap();
    int isValid() __asm__("FUN_080b75b4");

private:
    int m_values[89];
};

struct CNdlRegion {
    int m_header[6];
    char m_heap[356];
    char m_data[1];
};

struct CHeapOptions {
    int m_values[47];
    unsigned int m_heapSize;
};

class CLitDatabase;
class CXacDatabase;

int getSharedRegion(int id, CNdlRegion **region, unsigned int *size) __asm__("FUN_08e82a30");
char *alignAddress(char *address, int alignment) __asm__("FUN_082360f4");
void stopLoader() __asm__("FUN_0823610c");
void initNdlTypes() __asm__("FUN_080b79c0");
void initNdlFiles() __asm__("FUN_080b57bc");

extern CHeapOptions heapOptions __asm__("d_0987496c");

class CNdlLoader {
public:
    void initHeap() __asm__("FUN_0823674c");
    int useSharedHeap(char *start, unsigned int size) __asm__("FUN_08236550");

private:
    int m_value;
    int m_state;
    CNdlRegion *m_region;
    CNdlHeap *m_heap;
    int m_value2;
    CLitDatabase *m_lit;
    CXacDatabase *m_xacdb;
};

void CNdlLoader::initHeap()
{
    if (m_heap) {
        if (m_region && m_heap == (CNdlHeap *)m_region->m_heap)
            m_heap->~CNdlHeap();
        else
            delete m_heap;
        m_heap = 0;
    }
    CNdlRegion *region = 0;
    unsigned int size = 0;
    getSharedRegion(7, &region, &size);
    unsigned int minimum = heapOptions.m_heapSize;
    if (region && size >= minimum) {
        m_region = region;
        char *start = alignAddress(region->m_data, 8);
        size -= start - (char *)region;
        if (useSharedHeap(start, size))
            return;
        m_heap = new (m_region->m_heap) CNdlHeap(start, size, 10000, 1);
    } else {
        size = heapOptions.m_heapSize;
        m_heap = new CNdlHeap(size, 10000, 0);
    }
    if (!m_heap)
        stopLoader();
    if (!m_heap->isValid())
        stopLoader();
    initNdlTypes();
    initNdlFiles();
    navTrace(ndlTrace, s_heapReady, m_heap, size);
}
