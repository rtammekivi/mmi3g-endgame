/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CTmcPositionC1Ev=0x080d4288 */
#include "CGTmcFilters.h"
#include "CTmcKeyedStorage.h"
#include "CTmcSharedMemory.h"

enum { eMaximumDistance = 50000 };

class CTmcReference {
public:
    virtual int point(CTmcReferencePoint &point);
};

void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");
void measure(const CTmcReferencePoint &from, const CTmcReferencePoint &to, int &distance, short &direction) __asm__("FUN_08ca8194");

extern const char s_true[] __asm__("s_0983cd2c");
extern const char s_false[] __asm__("s_0983cd34");
extern const char s_radiusFilter[] __asm__("s_0983cd3c");

int CGTmc50kmRadiusFilter::update(int context)
{
    CTmcReference *reference = (CTmcReference *)context;
    CTmcPosition position;
    CTmcReferencePoint current;
    hbMemset(&current, 0, sizeof(current));
    if (reference)
        reference->point(current);
    int distance = 0;
    CTmcReferencePoint target;
    short direction;
    for (int i = 0; i < m_entries.count(); i++) {
        if (!m_memory)
            continue;
        int storageId = m_entries[i].m_storageId;
        if (m_memory->readPosition(storageId, 0, position) && position.m_x && position.m_y) {
            target.m_x = position.m_x;
            target.m_y = position.m_y;
            target.m_code = position.m_code;
            measure(current, target, distance, direction);
            m_entries[i];
            m_entries[i].m_isInside = distance <= eMaximumDistance;
        }
    }
    return CGTmcFilter::update(context);
}

int CGTmc50kmRadiusFilter::isInside(const int &storageId) const
{
    if (!m_memory)
        return 0;
    for (int i = 0; i < m_entries.count(); i++) {
        if (m_entries[i].m_storageId == storageId)
            return m_entries[i].m_isInside;
    }
    return 0;
}

CHBString CGTmc50kmRadiusFilter::describe(const int &storageId)
{
    CHBString text;
    text.format(s_radiusFilter, isInside(storageId) ? s_true : s_false);
    return text;
}

int CGTmc50kmRadiusFilter::eraseId(const int &storageId)
{
    int wasInside = 0;
    if (!m_memory)
        return 0;
    for (int i = 0; i < m_entries.count(); i++) {
        if (m_entries[i].m_storageId == storageId) {
            if (m_entries[i].m_isInside)
                wasInside = 1;
            m_entries.remove(i, i);
        }
    }
    CGTmcFilter::eraseId(storageId);
    return wasInside;
}

int CGTmc50kmRadiusFilter::insert(const int &storageId, int context)
{
    CTmcReference *reference = (CTmcReference *)context;
    CTmcPosition position;
    CTmcReferencePoint current;
    hbMemset(&current, 0, sizeof(current));
    if (reference)
        reference->point(current);
    STmcRadiusEntry entry(storageId);
    int distance = 0;
    CTmcReferencePoint target;
    short direction;
    if (m_memory && m_memory->readPosition(entry.m_storageId, 0, position) && position.m_x && position.m_y) {
        target.m_x = position.m_x;
        target.m_y = position.m_y;
        target.m_code = position.m_code;
        measure(current, target, distance, direction);
    }
    entry.m_isInside = distance <= eMaximumDistance;
    m_entries.append(entry);
    return CGTmcFilter::insert(storageId, context);
}
