/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc _ZN20CMmiDataSupplierVectC1Ev=0x08ed7794 _ZTV20CMmiDataSupplierVect=0x098a1a58 */
#pragma interface
#include "../kdv/kdvData.h"

struct SMmiVectorSearch {
    int m_values[17];
};

struct SMmiLookup {
    int m_values[5];
};

typedef int (*SMmiVectorStart)(SMmiVectorSearch *search, void *vector);

class CMmiDataSupplierVect {
public:
    CMmiDataSupplierVect();
    virtual int first(unsigned *way);
    virtual int next(unsigned *way);
    void setArea(const SKdvPoint *center, int size) __asm__("FUN_08ed789c");

private:
    SKdvPoint m_from;
    SKdvPoint m_to;
    SMmiVectorSearch m_search;
    SMmiVectorSearch m_result;
    char m_isStarted;
    int m_count;
    SMmiLookup m_lookup;
    SMmiVectorStart m_start;
};

extern const SKdvPoint noPoint __asm__("d_0943586c");
extern const char s_dataSupplier[] __asm__("s_098a1a68");

extern "C" void *memset(void *to, int value, unsigned size);

void openLookup(SMmiLookup *lookup, const char *name, SMmiVectorSearch *search) __asm__("FUN_0827213c");
int startVectorSearch(SMmiVectorSearch *search, void *vector) __asm__("FUN_08272044");
void movePoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c5a4");

CMmiDataSupplierVect::CMmiDataSupplierVect()
{
    m_from = noPoint;
    m_to = noPoint;
    memset(&m_search, 0, sizeof m_search);
    memset(&m_result, 0, sizeof m_result);
    m_isStarted = 0;
    m_count = 0;
    openLookup(&m_lookup, s_dataSupplier, &m_search);
    m_start = startVectorSearch;
}

void CMmiDataSupplierVect::setArea(const SKdvPoint *center, int size)
{
    m_from = *center;
    movePoint(&m_from, -size, -size);
    m_to = *center;
    movePoint(&m_to, size, size);
}
