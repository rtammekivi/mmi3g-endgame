/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGdbConvRouteRefIterator.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceFindLast __asm__("d_09824f4c");
extern const CGnTraceContext traceFindElement __asm__("d_09824f58");
extern const CGnTraceContext traceFindRange __asm__("d_09824f64");
extern const char s_last[] __asm__("s_09824b00");
extern const char s_canNotGetLastSortedRef[] __asm__("s_09824b08");
extern const char s_isSameElement[] __asm__("s_09824b40");
extern const char s_elementIsBeforeStart[] __asm__("s_09824bbc");
extern const char s_mPos0Erg0[] __asm__("s_09824bf4");
extern const char s_rangeCheckFailed[] __asm__("s_09824c0c");

static inline int isZero(int value) { return value == 0; }
static inline int isNonzero(int value) { return value != 0; }
static inline int isAbove(int value, int limit) { return value > limit; }
static inline int isPositive(int value) { return value >= 0; }

int CGdbConvRouteRefIterator::find(const CGdbLineRef &reference)
{
    if (!m_route.isValid())
        return 0;
    int amount = getRoute()->getTotalNumberOfReferences();
    if (amount <= 0)
        return 0;
    m_subPos = 0;
    if (m_pos >= amount) {
        const CGdbLineRef *last = getRoute()->getSorted(amount - 1);
        GN_LIGHT_ASSERT(last, &traceFindLast, GnError, 137, s_last, (s_canNotGetLastSortedRef, m_pos, amount, getRoute()->getTotalNumberOfReferences()));
        if (!last)
            return 0;
        if (compare(&reference, last) > 0)
            return 0;
        m_pos = amount - 1;
    }
    int result = compare(&reference, getRoute()->getSorted(m_pos));
    if (result == 0) {
        CGdbLineRef::operator=(*getRoute()->getSorted(m_pos));
        calcCorrectRawRouteCount();
        return 1;
    }
    if (result < 0) {
        if (isZero(m_pos) & isAbove(amount, 1)) {
            GN_LIGHT_ASSERT(!isGdbLineReference() || getElementIndex() == getRoute()->getSorted(m_pos)->getElementIndex(), &traceFindElement, GnError, 167, s_isSameElement, (s_elementIsBeforeStart));
            return 0;
        }
        int low = 0;
        int high = m_pos;
        for (;;) {
            m_pos = (low + high) / 2;
            if (m_pos == low && low >= high - 1)
                break;
            result = compare(&reference, getRoute()->getSorted(m_pos));
            if (result == 0) {
                CGdbLineRef::operator=(*getRoute()->getSorted(m_pos));
                m_subPos = 0;
                calcCorrectRawRouteCount();
                return 1;
            }
            if (result < 0)
                high = m_pos;
            else
                low = m_pos;
        }
        result = compare(&reference, getRoute()->getSorted(m_pos));
        if (result > 0 && m_pos < amount - 1) {
            m_pos++;
            result = compare(&reference, getRoute()->getSorted(m_pos));
        }
        GN_LIGHT_ASSERT(!(isNonzero(m_pos) & isPositive(result)), &traceFindRange, GnError, 205, s_mPos0Erg0, (s_rangeCheckFailed));
        CGdbLineRef::operator=(*getRoute()->getSorted(m_pos));
        calcCorrectRawRouteCount();
        return result == 0;
    }
    for (;;) {
        m_pos++;
        if (m_pos >= amount) {
            CGdbLineRef::operator=(*getRoute()->getSorted(amount - 1));
            return 0;
        }
        result = compare(&reference, getRoute()->getSorted(m_pos));
        if (result < 0) {
            CGdbLineRef::operator=(*getRoute()->getSorted(m_pos));
            calcCorrectRawRouteCount();
            return 0;
        }
        if (result == 0) {
            CGdbLineRef::operator=(*getRoute()->getSorted(m_pos));
            m_subPos = 0;
            calcCorrectRawRouteCount();
            return 1;
        }
    }
}
