/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CSegmentKindC1EPKi=0x082c2ecc _ZN13CSegmentFlagsC1Ev=0x08295d98 _ZN13CSegmentRangeC1Ev=0x0829130c _ZN13CSegmentRangeD1Ev=0x08290834 _ZN14CSegmentReaderC1ERK12CSegmentTest=0x0828cba2 */
#pragma interface
#include "CRGRouteList.h"
#include "CRGSegInfo.h"
#include "segmentPosition.h"

class CSegmentKind {
public:
    CSegmentKind(const int *attributes);

    int isBuiltUp() const __asm__("FUN_08295cbc");
    int isFerry() const __asm__("FUN_08295ca4");
    int isMotorway() const __asm__("FUN_082c2f1c");

    const int *m_attributes;
};

class CSegmentFlags {
public:
    CSegmentFlags();

    void clear() __asm__("FUN_0828cb90");
    void add(short bits) __asm__("FUN_08295cd4");
    CSegmentFlags &add(CSegmentFlags bits) __asm__("FUN_08295dac");

    unsigned short m_bits;
};

CSegmentFlags changedFlags(const CSegmentFlags *first, const CSegmentFlags *second) __asm__("FUN_0828c588");

class CSegmentRange {
public:
    CSegmentRange();
    virtual ~CSegmentRange();

    unsigned int count() const __asm__("FUN_082908cc");
    CTwid at(unsigned int index) const __asm__("FUN_08290c40");

    int m_4[32];
};

class CSegmentTest {
};

class CSegmentReader {
public:
    CSegmentReader(const CSegmentTest &test);

    int collect(const CSegmentRange &range, CSegmentFlags *flags) __asm__("FUN_08290c88");

    const CSegmentTest *m_test;
};

struct SRouteSpan {
    CRGRouteList *m_list;
    int m_first;
    int m_8[19];
    int m_last;
};

int readTurn(int from, int to, SSegmentPosition *position) __asm__("FUN_0829bc8c");
int readSegmentFlags(const CSegmentTest *test, const CTwid &twid, CSegmentFlags *flags) __asm__("FUN_08295ce8");
int collectFlags(const SRouteSpan *span, CSegmentFlags *flags) __asm__("FUN_08291bd0");

int readSegmentFlags(const CSegmentTest *test, const CTwid &twid, CSegmentFlags *flags)
{
    SSegmentPosition position;
    flags->clear();
    if (readTurn(twid.m_id, twid.m_direction, &position))
        return 0;
    CSegmentKind kind(&position.m_part.m_twid);
    if (kind.isBuiltUp())
        flags->add(64);
    if (kind.isFerry())
        flags->add(128);
    if (kind.isMotorway())
        flags->add(1);
    return 1;
}

int CSegmentReader::collect(const CSegmentRange &range, CSegmentFlags *flags)
{
    flags->clear();
    CSegmentFlags last;
    CSegmentFlags current;
    for (unsigned int i = 0; i < range.count(); i++) {
        if (readSegmentFlags(m_test, range.at(i), &current) != 1) {
            flags->clear();
            return 0;
        }
        if (i)
            flags->add(changedFlags(&current, &last));
        last = current;
    }
    return 1;
}

int collectFlags(const SRouteSpan *span, CSegmentFlags *flags)
{
    flags->clear();
    CSegmentRange range;
    span->m_list->copyIds(span->m_first, span->m_last, &range);
    return CSegmentReader(CSegmentTest()).collect(range, flags);
}
