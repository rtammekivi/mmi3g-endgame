/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZTV13CTmcRadiusKey=0x093e7bd8 _ZN14CTmcOrderedKeyC2EP10CTmcSourcei=0x080fad1c _ZN13CTmcRadiusKeyC1EP10CTmcSourcei=0x080faa34 _ZN12CTmcPositionC1Ev=0x080d4288 */
#include "CTmcKeyedStorage.h"
#include "CTmcSharedMemory.h"

class CTmcEventCodeList {
public:
    int index(const unsigned &code) const __asm__("FUN_080dd9b4");
};

class CTmcReference {
public:
    virtual int point(CTmcReferencePoint &point);
    virtual int routePosition(int &position);
};

void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");
void measure(const CTmcReferencePoint &from, const CTmcReferencePoint &to, int &distance, short &direction) __asm__("FUN_08ca8194");

extern const char s_key[] __asm__("s_093e7c84");

CHBString CTmcOrderedKey::toString()
{
    CHBString text;
    text.format(s_key, name().c_str(), m_messageId, m_storageId, m_index, values().c_str());
    return text;
}

int CTmcOrderedKey::isOnRoute()
{
    if (!m_memory)
        return 0;
    int onRoute = 0;
    m_memory->readOnRoute(m_storageId, onRoute);
    return onRoute;
}

int CTmcOrderedKey::state(int context)
{
    const CTmcEventCodeList &codes = *(const CTmcEventCodeList *)context;
    unsigned short unmapped[4] = {0, 0, 0, 0};
    if (!m_memory)
        return 0;
    m_memory->readUnmappedCodes(m_storageId, unmapped, 4);
    if (unmapped[0]) {
        if (codes.index(unmapped[0]) >= 0)
            return 1;
    } else if (unmapped[1]) {
        if (codes.index(unmapped[1]) >= 0)
            return 1;
    } else if (unmapped[2]) {
        if (codes.index(unmapped[2]) >= 0)
            return 1;
    } else if (unmapped[3]) {
        if (codes.index(unmapped[3]) >= 0)
            return 1;
    }
    return 0;
}

CTmcRadiusKey::CTmcRadiusKey(CTmcSource *source, int storageId)
    : CTmcOrderedKey(source, storageId), m_distance(0), m_direction(0), m_isOnRoute(0)
{
    hbMemset(&m_reference, 0, sizeof(m_reference));
    m_routePosition = 0;
    if (source)
        ((const CTmcSharedMemory *)source)->readOnRoute(storageId, m_isOnRoute);
}

int CTmcRadiusKey::update(int context, int mode)
{
    CTmcReference *reference = (CTmcReference *)context;
    if (!reference)
        return 0;
    if (!m_memory)
        return 0;
    m_memory->readOnRoute(m_storageId, m_isOnRoute);
    if (m_isOnRoute && reference->routePosition(m_routePosition) && m_routePosition != -1) {
        m_distance = m_routePosition - m_memory->readField(m_storageId, 4);
        return 1;
    }
    CTmcPosition position;
    if (!reference->point(m_reference))
        return 0;
    m_distance = 0;
    m_direction = 0;
    CTmcReferencePoint begin;
    short beginDirection;
    CTmcReferencePoint end;
    short endDirection;
    short direction;
    int distance;
    if (m_memory->readPosition(m_storageId, 0, position)) {
        if (position.m_x || position.m_y) {
            begin.m_x = position.m_x;
            begin.m_y = position.m_y;
            begin.m_code = position.m_code;
            measure(m_reference, begin, m_distance, beginDirection);
            m_direction = beginDirection;
            if (!mode) {
                distance = 0;
                if (!m_memory->readPosition(m_storageId, 1, position))
                    return 1;
                end.m_x = position.m_x;
                end.m_y = position.m_y;
                end.m_code = position.m_code;
                measure(m_reference, end, distance, endDirection);
                if (distance < m_distance) {
                    m_distance = distance;
                    m_direction = endDirection;
                }
            }
        } else if (m_memory->readPosition(m_storageId, 1, position)) {
            end.m_x = position.m_x;
            end.m_y = position.m_y;
            end.m_code = position.m_code;
            measure(m_reference, end, m_distance, direction);
            m_direction = direction;
        }
    }
    return 1;
}

int CTmcRadiusKey::operator<(const CTmcRadiusKey &other) const
{
    if (m_distance != other.m_distance)
        return m_distance > other.m_distance;
    return m_messageId > other.m_messageId;
}
