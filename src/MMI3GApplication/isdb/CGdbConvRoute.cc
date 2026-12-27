/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 qsort=0x08049718 _ZN13CGdbConvRouteC1Ei=0x08cc11d4 _ZN20CGdbConvRoutePointerC1EP11CHeapObject=0x08cc4248 _ZTV13CGdbConvRoute=0x09825024 _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c */
#include "CGdbConvRoute.h"
#include "CGdb.h"
#include "CGnTrace.h"

extern "C" void *memset(void *target, int value, unsigned size);

extern "C" void qsort(void *base, unsigned amount, unsigned size, int (*compare)(const void *first, const void *second));
int compareReferences(const void *first, const void *second) __asm__("FUN_08cae3a4");

extern const CGnTraceContext traceGetSorted __asm__("d_09825ffc");
extern const CGnTraceContext traceGetWritableSorted __asm__("d_09826008");
extern const CGnTraceContext traceGetUnsortedPosition __asm__("d_09826014");
extern const CGnTraceContext traceGetUnsortedPositionNull __asm__("d_09826020");
extern const CGnTraceContext traceGetUnsortedPredecessor __asm__("d_0982602c");
extern const CGnTraceContext traceGetUnsortedSuccessor __asm__("d_09826038");
extern const CGnTraceContext traceGetReferencesForRawVector __asm__("d_09826044");
extern const CGnTraceContext traceCopy_from __asm__("d_09825fcc");
extern const CGnTraceContext traceFindRoutePos __asm__("d_09825fd8");
extern const CGnTraceContext traceIndex_erstellen __asm__("d_09825ff0");
extern const char s_indexindex0IndexindexMNumberOfLineRefs[] __asm__("s_09825d48");
extern const char s_invalidArrayAccess[] __asm__("s_09825910");
extern const char s_vMVerweise[] __asm__("s_09825de0");
extern const char s_invalidNumberOfLinks[] __asm__("s_09825df0");
extern const char s_no[] __asm__("s_09825e08");
extern const char s_nullPointerException[] __asm__("s_09825e0c");
extern const char s_vVMVerweiseVM[] __asm__("s_09825e58");
extern const char s_invalidParameterSet[] __asm__("s_09825e94");
extern const char s_anzMVecSize[] __asm__("s_098251b8");
extern const char s_numberOutOfRange[] __asm__("s_098251cc");
extern const char s_posFirstRefFromSame8[] __asm__("s_09825f0c");
extern const char s_yetAnotherWeirdAssertion[] __asm__("s_09825960");
extern const char s_false[] __asm__("s_098256e4");
extern const char s_noReferenceFound[] __asm__("s_09825f28");
extern const char s_startAt0[] __asm__("s_09825234");
extern const char s_invalidStart[] __asm__("s_09825244");
extern const char s_mNumberOfLineRefs0MNumberOfLineRefsM[] __asm__("s_098258d4");

const CGdbLineRef *CGdbConvRoute::getSorted(int index) const
{
    GN_LIGHT_ASSERT(index >= 0 && index < m_numberOfLineRefs, &traceGetSorted, GnError, 1010, s_indexindex0IndexindexMNumberOfLineRefs, (s_invalidArrayAccess));
    return m_sorted[index];
}

CGdbLineRef *CGdbConvRoute::getWritableSorted(int index)
{
    GN_LIGHT_ASSERT(index >= 0 && index < m_numberOfLineRefs, &traceGetWritableSorted, GnError, 1018, s_indexindex0IndexindexMNumberOfLineRefs, (s_invalidArrayAccess));
    return m_sorted[index];
}

int CGdbConvRoute::getUnsortedPosition(const CGdbLineRef *reference) const
{
    if (reference) {
        GN_LIGHT_ASSERT(reference >= m_references, &traceGetUnsortedPosition, GnError, 1028, s_vMVerweise, (s_invalidNumberOfLinks));
        return reference - m_references;
    }
    GN_LIGHT_ASSERT(0, &traceGetUnsortedPositionNull, GnError, 1033, s_no, (s_nullPointerException));
    return 0;
}

const CGdbLineRef *CGdbConvRoute::getUnsortedPredecessor(const CGdbLineRef *reference) const
{
    GN_LIGHT_ASSERT(reference && reference >= m_references && reference < m_references + m_numberOfLineRefs,
                    &traceGetUnsortedPredecessor, GnError, 1056, s_vVMVerweiseVM, (s_invalidParameterSet));
    if (!reference || reference < m_references || reference >= m_references + m_numberOfLineRefs)
        return 0;
    if (reference && reference > m_references)
        return reference - 1;
    return 0;
}

const CGdbLineRef *CGdbConvRoute::getUnsortedSuccessor(const CGdbLineRef *reference) const
{
    GN_LIGHT_ASSERT(reference && reference >= m_references && reference < m_references + m_numberOfLineRefs,
                    &traceGetUnsortedSuccessor, GnError, 1078, s_vVMVerweiseVM, (s_invalidParameterSet));
    if (reference && reference + 1 < m_references + m_numberOfLineRefs)
        return reference + 1;
    return 0;
}

int CGdbConvRoute::getEndRawPos() const
{
    if (m_numberOfLineRefs > 0)
        return m_references[m_numberOfLineRefs - 1].getNextRawRoutePos();
    return 0;
}

int CGdbConvRoute::findReferencesForRawPos(int rawPos, int &first, int &last) const
{
    int position = findRoutePosForRawPos(rawPos, 0);
    first = position;
    last = position;
    if (first < m_numberOfLineRefs) {
        while (last < m_numberOfLineRefs && m_references[last].getRawRoutePos() <= rawPos)
            last++;
        return 1;
    }
    return 0;
}

void CGdbConvRoute::getReferencesForRawVector(int rawPos, const CGdbLineRef *&first, int &amount, int startIndex) const
{
    CGnTraceScope trace(&traceGetReferencesForRawVector);
    const CGdbLineRef *position;
    if (startIndex >= 0 && startIndex < m_numberOfLineRefs &&
        (position = getSorted(startIndex))->containsRawPos(rawPos)) {
        first = position;
        while (first > m_references && (first - 1)->containsRawPos(rawPos)) {
            first--;
            if (!(position - first < 8))
                GN_ASSERT(&traceGetReferencesForRawVector, GnError, 1207, s_posFirstRefFromSame8, (s_yetAnotherWeirdAssertion));
        }
    } else {
        for (position = m_references; position < m_references + m_numberOfLineRefs; position++) {
            if (position->containsRawPos(rawPos))
                break;
        }
        if (position >= m_references + m_numberOfLineRefs) {
            GN_ASSERT(&traceGetReferencesForRawVector, GnError, 1222, s_false, (s_noReferenceFound));
            first = 0;
            amount = 0;
        }
        first = position;
    }
    while (position < m_references + m_numberOfLineRefs && position->containsRawPos(rawPos)) {
        position++;
        if (!(position - first < 8))
            GN_ASSERT(&traceGetReferencesForRawVector, GnError, 1235, s_posFirstRefFromSame8, (s_yetAnotherWeirdAssertion));
    }
    amount = position - first;
}

int CGdbConvRoute::findNextGap(int rawPos, int &position, int &gapRawPos) const
{
    position = findRoutePosForRawPos(rawPos, 0);
    gapRawPos = rawPos;
    while (position + 1 < m_numberOfLineRefs) {
        const CGdbLineRef *current = &m_references[position];
        const CGdbLineRef *next = current + 1;
        if (current->getNextRawRoutePos() == next->getRawRoutePos() &&
            (current->isGdbLineReference() != next->isGdbLineReference() || current->m_tileId != next->m_tileId ||
             current->getElementIndex() != next->getElementIndex())) {
            gapRawPos = next->getRawRoutePos();
            position++;
            return 1;
        }
        position++;
    }
    return 0;
}

void CGdbConvRoute::clear()
{
    m_numberOfLineRefs = 0;
    m_36 = 0;
    m_isComplete = 0;
    memset(m_references, 0, m_vectorSize * sizeof(CGdbLineRef));
    memset(m_sorted, 0, m_vectorSize * sizeof(CGdbLineRef *));
}

CGdbConvRoutePointer CGdbConvRoute::create(int size, CGdb *gdb)
{
    return CGdbConvRoutePointer(new (gdb->getManagement(), size * (sizeof(CGdbLineRef) + sizeof(CGdbLineRef *)))
                                    CGdbConvRoute(size));
}

void CGdbConvRoute::copyFrom(const CGdbConvRoute &other)
{
    CGnTraceScope trace(&traceCopy_from);
    int amount = other.m_numberOfLineRefs;
    if (!(amount <= m_vectorSize))
        GN_ASSERT(&traceCopy_from, GnError, 118, s_anzMVecSize, (s_numberOutOfRange));
    if (amount > m_vectorSize)
        amount = m_vectorSize;
    m_numberOfLineRefs = amount;
    m_36 = other.m_36;
    for (int index = 0; index < amount; index++) {
        m_references[index] = other.m_references[index];
        m_sorted[index] = 0;
    }
}

int CGdbConvRoute::findRoutePosForRawPos(int rawPos, int startAt) const
{
    GN_LIGHT_ASSERT(startAt >= 0, &traceFindRoutePos, GnError, 1106, s_startAt0, (s_invalidStart));
    int position = startAt;
    while (position < m_numberOfLineRefs && m_references[position].getNextRawRoutePos() <= rawPos)
        position++;
    return position;
}

void CGdbConvRoute::createIndex()
{
    CGnTraceScope trace(&traceIndex_erstellen);
    if (!(m_numberOfLineRefs >= 0 && m_numberOfLineRefs <= m_vectorSize))
        GN_ASSERT(&traceIndex_erstellen, GnError, 978, s_mNumberOfLineRefs0MNumberOfLineRefsM, (s_invalidArrayAccess));
    if (!(m_numberOfLineRefs >= 0 && m_numberOfLineRefs <= m_vectorSize))
        return;
    if (m_numberOfLineRefs > 0 && m_numberOfLineRefs <= m_vectorSize) {
        int index;
        for (index = 0; index < m_numberOfLineRefs; index++)
            m_sorted[index] = &m_references[index];
        for (; index < m_vectorSize && m_sorted[index]; index++)
            m_sorted[index] = 0;
        qsort(m_sorted, m_numberOfLineRefs, sizeof(CGdbLineRef *), compareReferences);
    }
}

extern const CGnTraceContext traceConstructor __asm__("d_09825fc0");
extern const char s_sizeCheck[] __asm__("s_09825150");
extern const char s_memoryTooSmall[] __asm__("s_09825188");

CGdbConvRoute::CGdbConvRoute(int size)
    : CHeapObject(22, 0), m_vectorSize(size), m_44(0)
{
    CGnTraceScope trace(&traceConstructor);
    char *position = (char *)(this + 1);
    m_references = (CGdbLineRef *)position;
    position += size * sizeof(CGdbLineRef);
    m_sorted = (CGdbLineRef **)position;
    position += size * sizeof(CGdbLineRef *);
    if (position > (char *)this + m_size)
        GN_ASSERT(&traceConstructor, GnError, 51, s_sizeCheck, (s_memoryTooSmall));
    clear();
}
