/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _ZN20CGNavMorphableVectorC1EPK22CGNavRouteMemoryConfig=0x0815cfc4 _ZN22CGNavRouteMemoryVectorC1Ev=0x08153ee0 _ZN28CGNavSortedRouteMemoryVectorC1Ei=0x0815cf9c _ZN14CGNavRouteInfoC1Ev=0x08153228 _ZN20CGNavFreeIdentifiersC1Ei=0x0815b684 _ZN20CGNavFreeIdentifiersD1Ev=0x08111b6c _ZN25CGNavRouteMemoryContainerC1ERKS_=0x08158928 */
#include "CGNavRouteMemory.h"

class CGNavFreeIdentifiers {
public:
    CGNavFreeIdentifiers(int capacity);
    ~CGNavFreeIdentifiers();
    void append(const int &isFree) __asm__("FUN_08116270");
    int &operator[](int index) __asm__("FUN_08113974");

private:
    int m_data[4];
};

extern const CHBTraceInfo s_trace __asm__("d_09a6dc38");
extern const char s_size[] __asm__("s_093ffb48");
extern const char s_size_[] __asm__("s_093ffb78");
extern const char s_rc_RMTypes_OK[] __asm__("s_093ffb84");
extern const char s_brace[] __asm__("s_093ffb98");
extern const char s_rc_RMTypes_FAILED[] __asm__("s_093ffb9c");
extern const char s_format[] __asm__("s_093ffbb4");
extern const char s_id[] __asm__("s_093ffbd8");
extern const char s_rc_RMTypes_FULL[] __asm__("s_093ffc10");
extern const char s_rc_RMTypes_OK_[] __asm__("s_093ffc28");
extern const char s_index[] __asm__("s_093ffc3c");
extern const char s_index_[] __asm__("s_093ffc6c");
extern const char s_rc_RMTypes_ROUTE_NOT_FOUND[] __asm__("s_093ffc7c");
extern const char s_index__[] __asm__("s_093ffc9c");
extern const char s_id_[] __asm__("s_093ffcd0");
extern const char s_RIVec[] __asm__("s_093ffd08");
extern const char s_routeInfo[] __asm__("s_093ffd54");
extern const char s_CGNavRouteMemoryContainer_vec[] __asm__("s_093ffd68");
extern const char s_rmc[] __asm__("s_093ffdc0");
extern const char s_cont_UInt32_index[] __asm__("s_093ffdcc");
extern const char s_cont[] __asm__("s_093ffe1c");
extern const char s_cont_UInt32_index_[] __asm__("s_093ffe28");
extern const char s_rc[] __asm__("s_093ffe78");
extern const char s_rc_RMTypes_ALREADY_EXIST[] __asm__("s_093ffe84");
extern const char s_const_CGNavRouteMemoryConfig_config[] __asm__("s_093ffea4");
const char *const &currentProcessName() __asm__("FUN_0804d424");

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

int CGNavMorphableVector::size(int &size)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_size, m_name.c_str()));
    switch (m_config->getStorageMode()) {
    case RM_SORTED:
        size = m_sorted.count();
        TRACE_DEBUG((s_size_, size));
        TRACE_DEBUG((s_rc_RMTypes_OK));
        TRACE_DEBUG((s_brace));
        return RM_OK;
    case RM_MANUAL:
        size = m_manual.count();
        TRACE_DEBUG((s_size_, size));
        TRACE_DEBUG((s_rc_RMTypes_OK));
        TRACE_DEBUG((s_brace));
        return RM_OK;
    }
    TRACE_DEBUG((s_rc_RMTypes_FAILED));
    TRACE_DEBUG((s_brace));
    return RM_FAILED;
}

int CGNavMorphableVector::clear()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format, m_name.c_str()));
    switch (m_config->getStorageMode()) {
    case RM_SORTED:
        while (m_sorted.count() > 0)
            m_sorted.remove(0, 0);
        TRACE_DEBUG((s_rc_RMTypes_OK));
        TRACE_DEBUG((s_brace));
        return RM_OK;
    case RM_MANUAL:
        while (m_manual.count() > 0)
            m_manual.remove(0, 0);
        TRACE_DEBUG((s_rc_RMTypes_OK));
        TRACE_DEBUG((s_brace));
        return RM_OK;
    }
    TRACE_DEBUG((s_rc_RMTypes_FAILED));
    TRACE_DEBUG((s_brace));
    return RM_FAILED;
}

int CGNavMorphableVector::findFreeIdManual(unsigned &id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_id, m_name.c_str()));
    unsigned count = m_manual.count();
    unsigned capacity = m_config->getCapacity();
    if (count >= capacity) {
        TRACE_DEBUG((s_rc_RMTypes_FULL));
        TRACE_DEBUG((s_brace));
        return RM_FULL;
    }
    CGNavFreeIdentifiers identifiers(capacity);
    for (unsigned i = 0; i < capacity; i++)
        identifiers.append(1);
    for (unsigned i = 0; i < count; i++)
        identifiers[m_manual[i].m_id] = 0;
    for (unsigned i = 0; i < capacity; i++) {
        if (identifiers[i]) {
            id = i;
            TRACE_DEBUG((s_rc_RMTypes_OK_));
            TRACE_DEBUG((s_brace));
            return RM_OK;
        }
    }
    TRACE_DEBUG((s_rc_RMTypes_FULL));
    TRACE_DEBUG((s_brace));
    return RM_FULL;
}

int CGNavMorphableVector::get(CGNavRouteMemoryContainer &container, unsigned index)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_index, m_name.c_str()));
    TRACE_DEBUG((s_index_, index));
    switch (m_config->getStorageMode()) {
    case RM_SORTED:
        for (int i = m_sorted.count() - 1; i >= 0; i--) {
            if (m_sorted[i].m_id == index) {
                container = m_sorted[i];
                TRACE_DEBUG((s_rc_RMTypes_OK));
                TRACE_DEBUG((s_brace));
                return RM_OK;
            }
        }
        TRACE_DEBUG((s_rc_RMTypes_ROUTE_NOT_FOUND));
        TRACE_DEBUG((s_brace));
        return RM_ROUTE_NOT_FOUND;
    case RM_MANUAL:
        for (int i = m_manual.count() - 1; i >= 0; i--) {
            if (m_manual[i].m_id == index) {
                container = m_manual[i];
                TRACE_DEBUG((s_rc_RMTypes_OK));
                TRACE_DEBUG((s_brace));
                return RM_OK;
            }
        }
        TRACE_DEBUG((s_rc_RMTypes_ROUTE_NOT_FOUND));
        TRACE_DEBUG((s_brace));
        return RM_ROUTE_NOT_FOUND;
    }
    TRACE_DEBUG((s_rc_RMTypes_FAILED));
    TRACE_DEBUG((s_brace));
    return RM_FAILED;
}

int CGNavMorphableVector::remove(unsigned index)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_index__, m_name.c_str()));
    TRACE_DEBUG((s_index_, index));
    switch (m_config->getStorageMode()) {
    case RM_SORTED:
        for (int i = m_sorted.count() - 1; i >= 0; i--) {
            if (m_sorted[i].m_id == index) {
                m_sorted.remove(i, i);
                TRACE_DEBUG((s_rc_RMTypes_OK));
                TRACE_DEBUG((s_brace));
                return RM_OK;
            }
        }
        TRACE_DEBUG((s_rc_RMTypes_ROUTE_NOT_FOUND));
        TRACE_DEBUG((s_brace));
        return RM_ROUTE_NOT_FOUND;
    case RM_MANUAL:
        for (int i = m_manual.count() - 1; i >= 0; i--) {
            if (m_manual[i].m_id == index) {
                m_manual.remove(i, i);
                TRACE_DEBUG((s_rc_RMTypes_OK));
                TRACE_DEBUG((s_brace));
                return RM_OK;
            }
        }
        TRACE_DEBUG((s_rc_RMTypes_ROUTE_NOT_FOUND));
        TRACE_DEBUG((s_brace));
        return RM_ROUTE_NOT_FOUND;
    }
    TRACE_DEBUG((s_rc_RMTypes_FAILED));
    TRACE_DEBUG((s_brace));
    return RM_FAILED;
}

int CGNavMorphableVector::findFreeIdSorted(unsigned &id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_id_, m_name.c_str()));
    unsigned count = m_sorted.count();
    unsigned capacity = m_config->getCapacity();
    if (count >= capacity) {
        TRACE_DEBUG((s_rc_RMTypes_FULL));
        TRACE_DEBUG((s_brace));
        return RM_FULL;
    }
    CGNavFreeIdentifiers identifiers(capacity);
    for (unsigned i = 0; i < capacity; i++)
        identifiers.append(1);
    for (unsigned i = 0; i < count; i++)
        identifiers[m_sorted[i].m_id] = 0;
    for (unsigned i = 0; i < capacity; i++) {
        if (identifiers[i]) {
            id = i;
            TRACE_DEBUG((s_rc_RMTypes_OK));
            TRACE_DEBUG((s_brace));
            return RM_OK;
        }
    }
    TRACE_DEBUG((s_rc_RMTypes_FULL));
    TRACE_DEBUG((s_brace));
    return RM_FULL;
}

int CGNavMorphableVector::getRouteInfoVector(CGNavRouteInfoVector &infos)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_RIVec, m_name.c_str()));
    infos.clear();
    CGNavRouteInfo info;
    int i;
    switch (m_config->getStorageMode()) {
    case RM_SORTED:
        for (i = 0; i < m_sorted.count(); i++) {
            m_sorted[i].getRouteInfo(info);
            infos.append(info);
            TRACE_DEBUG((s_routeInfo, info.toString().c_str()));
        }
        break;
    case RM_MANUAL:
        for (i = 0; i < m_manual.count(); i++) {
            m_manual[i].getRouteInfo(info);
            infos.append(info);
            TRACE_DEBUG((s_routeInfo, info.toString().c_str()));
        }
        break;
    }
    TRACE_DEBUG((s_rc_RMTypes_OK));
    TRACE_DEBUG((s_brace));
    return RM_OK;
}

int CGNavMorphableVector::getAllRoutes(CGNavRouteMemoryVector &routes)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_CGNavRouteMemoryContainer_vec, m_name.c_str()));
    routes.clear();
    int i;
    switch (m_config->getStorageMode()) {
    case RM_SORTED:
        for (i = 0; i < m_sorted.count(); i++) {
            routes.append(m_sorted[i]);
            TRACE_DEBUG((s_rmc, m_sorted[i].toString().c_str()));
        }
        break;
    case RM_MANUAL:
        for (i = 0; i < m_manual.count(); i++) {
            routes.append(m_manual[i]);
            TRACE_DEBUG((s_rmc, m_manual[i].toString().c_str()));
        }
        break;
    }
    TRACE_DEBUG((s_rc_RMTypes_OK));
    TRACE_DEBUG((s_brace));
    return RM_OK;
}

int CGNavMorphableVector::set(const CGNavRouteMemoryContainer &container, unsigned index)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_cont_UInt32_index, m_name.c_str()));
    TRACE_DEBUG((s_cont, container.toString().c_str()));
    TRACE_DEBUG((s_index_, index));
    switch (m_config->getStorageMode()) {
    case RM_SORTED:
        for (int i = m_sorted.count() - 1; i >= 0; i--) {
            if (m_sorted[i].m_id == index) {
                m_sorted.remove(i, i);
                m_sorted.insert(container);
                TRACE_DEBUG((s_rc_RMTypes_OK));
                TRACE_DEBUG((s_brace));
                return RM_OK;
            }
        }
        break;
    case RM_MANUAL:
        for (int i = m_manual.count() - 1; i >= 0; i--) {
            if (m_manual[i].m_id == index) {
                m_manual[i] = container;
                TRACE_DEBUG((s_rc_RMTypes_OK));
                TRACE_DEBUG((s_brace));
                return RM_OK;
            }
        }
        TRACE_DEBUG((s_rc_RMTypes_ROUTE_NOT_FOUND));
        TRACE_DEBUG((s_brace));
        return RM_ROUTE_NOT_FOUND;
    }
    TRACE_DEBUG((s_rc_RMTypes_FAILED));
    TRACE_DEBUG((s_brace));
    return RM_FAILED;
}

CGNavMorphableVector::CGNavMorphableVector(const CGNavRouteMemoryConfig *config)
    : m_config(config), m_sorted(config->getSortOrder()), m_name(currentProcessName())
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_const_CGNavRouteMemoryConfig_config, m_name.c_str()));
    TRACE_DEBUG((s_brace));
    switch (m_config->getStorageMode()) {
    case RM_SORTED:
        m_sorted.reserve(m_config->getCapacity());
        break;
    case RM_MANUAL:
        m_manual.reserve(m_config->getCapacity());
        break;
    }
}

int CGNavMorphableVector::add(const CGNavRouteMemoryContainer &container, unsigned &index)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_cont_UInt32_index_, m_name.c_str()));
    TRACE_DEBUG((s_cont, container.toString().c_str()));
    TRACE_DEBUG((s_index_, index));
    switch (m_config->getStorageMode()) {
    case RM_SORTED: {
        if (m_sorted.count() >= (int)m_config->getCapacity()) {
            TRACE_DEBUG((s_rc_RMTypes_FULL));
            TRACE_DEBUG((s_brace));
            return RM_FULL;
        }
        unsigned id;
        int result = findFreeIdSorted(id);
        if (result != RM_OK) {
            TRACE_DEBUG((s_rc, result));
            TRACE_DEBUG((s_brace));
            return result;
        }
        CGNavRouteMemoryContainer copy(container);
        copy.m_id = id;
        index = id;
        if (m_sorted.insert(copy)) {
            TRACE_DEBUG((s_rc_RMTypes_OK));
            TRACE_DEBUG((s_brace));
            return RM_OK;
        }
        TRACE_DEBUG((s_rc_RMTypes_ALREADY_EXIST));
        TRACE_DEBUG((s_brace));
        return RM_ALREADY_EXIST;
    }
    case RM_MANUAL: {
        if (m_manual.count() >= (int)m_config->getCapacity()) {
            TRACE_DEBUG((s_rc_RMTypes_FULL));
            TRACE_DEBUG((s_brace));
            return RM_FULL;
        }
        unsigned id;
        int result = findFreeIdManual(id);
        if (result != RM_OK) {
            TRACE_DEBUG((s_rc, result));
            TRACE_DEBUG((s_brace));
            return result;
        }
        CGNavRouteMemoryContainer copy(container);
        copy.m_id = id;
        m_manual.insert(index, 1, &copy);
        index = id;
        TRACE_DEBUG((s_rc_RMTypes_OK));
        TRACE_DEBUG((s_brace));
        return RM_OK;
    }
    }
    return RM_FAILED;
}

