/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerC1EPK22CGNavRouteMemoryConfig=0x081586ec _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _ZN20CGNavMorphableVectorC1EPK22CGNavRouteMemoryConfig=0x0815cfc4 _ZN16CGNavRouteMemoryC1EPK22CGNavRouteMemoryConfig=0x0815ab10 */
#include "CGNavRouteMemory.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6dc2c");
extern const char s_cont_UInt32_index[] __asm__("s_093ff3b8");
extern const char s_cont[] __asm__("s_093ff408");
extern const char s_brace[] __asm__("s_093ff414");
extern const char s_id_CGNavRouteMemoryContainer_resultContainer[] __asm__("s_093ff418");
extern const char s_id[] __asm__("s_093ff470");
extern const char s_resultContainer[] __asm__("s_093ff47c");
extern const char s_rc[] __asm__("s_093ff494");
extern const char s_rc_RMTypes_OK[] __asm__("s_093ff56c");
extern const char s_getRouteInfo[] __asm__("s_093ff580");
extern const char s_riv[] __asm__("s_093ff5c4");
extern const char s_CGNavRouteMemoryContainer_vec[] __asm__("s_093ff5d0");
extern const char s_rmc[] __asm__("s_093ff624");
extern const char s_id_THBVector_UInt32_keys[] __asm__("s_093ff634");
extern const char s_keyId[] __asm__("s_093ff680");
extern const char s_format[] __asm__("s_093ff690");
extern const char s_creationTime[] __asm__("s_093ff6c4");
extern const char s_lastChangeTime[] __asm__("s_093ff6dc");
extern const char s_lastAccessTime[] __asm__("s_093ff6f4");
extern const char s_changeCount[] __asm__("s_093ff70c");
extern const char s_accessCount[] __asm__("s_093ff720");
extern const char s_id_bool_visible[] __asm__("s_093ff734");
extern const char s_visible[] __asm__("s_093ff774");
extern const char s_id_CHBString_title[] __asm__("s_093ff784");
extern const char s_title[] __asm__("s_093ff7c8");
extern const char s_id_CGNavRoute_route_Int32_icon_bool_visible_bool[] __asm__("s_093ff7d8");
extern const char s_route[] __asm__("s_093ff870");
extern const char s_icon[] __asm__("s_093ff880");
extern const char s_trail[] __asm__("s_093ff88c");
extern const char s_generatedTitle[] __asm__("s_093ff89c");
extern const char s_route_Int32_icon_bool_visible_bool_trail_CHBStri[] __asm__("s_093ff8b4");
extern const char s_generateTitle[] __asm__("s_093ff940");
extern const char s_index[] __asm__("s_093ff958");
extern const char s_format_[] __asm__("s_093ff968");
extern const char s_id_UInt32_key[] __asm__("s_093ff99c");
extern const char s_key[] __asm__("s_093ff9dc");
extern const char s_rc_RMTypes_METADATA_NOT_FOUND[] __asm__("s_093ff9e8");
extern const char s_id_UInt32_key_CHBByteStream_value[] __asm__("s_093ffa0c");
extern const char s_value_size[] __asm__("s_093ffa60");
extern const char s_id_[] __asm__("s_093ffa74");
extern const char s_id_UInt32_key_CHBByteStream_value_[] __asm__("s_093ffaa8");
const char *const &currentProcessName() __asm__("FUN_0804d424");

int CGNavRouteMemory::addRoute(const CGNavRouteMemoryContainer &container, unsigned &index)
{
    CHBTrace trace(&s_trace);
    if (trace.isEnabled(8)) {
        trace.info(s_cont_UInt32_index, m_name.c_str());
        trace.info(s_cont, container.toString().c_str());
        trace.info(s_brace);
    }
    return m_routes.add(container, index);
}

int CGNavRouteMemory::getRoute(unsigned id, CGNavRouteMemoryContainer &container)
{
    CHBTrace trace(&s_trace);
    int result = m_routes.get(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_CGNavRouteMemoryContainer_resultContainer, m_name.c_str());
        trace.info(s_id, id);
        trace.info(s_resultContainer, container.toString().c_str());
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::setRoute(unsigned id, const CGNavRouteMemoryContainer &container)
{
    CHBTrace trace(&s_trace);
    int result = m_routes.set(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_CGNavRouteMemoryContainer_resultContainer, m_name.c_str());
        trace.info(s_id, id);
        trace.info(s_cont, container.toString().c_str());
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::getRouteInfo(CGNavRouteInfoVector &infos)
{
    CHBTrace trace(&s_trace);
    int result = m_routes.getRouteInfoVector(infos);
    if (trace.isEnabled(8)) {
        trace.info(s_getRouteInfo, m_name.c_str());
        for (int i = 0; i < infos.m_count; i++)
            trace.info(s_riv, i);
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::getAllRoutes(CGNavRouteMemoryVector &routes)
{
    CHBTrace trace(&s_trace);
    int result = m_routes.getAllRoutes(routes);
    if (trace.isEnabled(64))
        trace.debug(s_CGNavRouteMemoryContainer_vec, m_name.c_str());
    for (int i = 0; i < routes.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_rmc, i, routes[i].toString().c_str());
    }
    if (trace.isEnabled(8)) {
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::getMetaDataKeys(unsigned id, CGNavRouteMemoryKeys &keys)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container;
    int result = m_routes.get(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_THBVector_UInt32_keys, m_name.c_str());
        trace.info(s_id, id);
    }
    if (result == RM_OK) {
        int count = container.m_metaData.count();
        keys.resize(0, 0);
        for (int i = 0; i < count; i++) {
            unsigned key = container.m_metaData[i].m_key;
            keys.append(key);
            if (trace.isEnabled(64))
                trace.debug(s_keyId, key);
        }
        if (trace.isEnabled(8)) {
            trace.info(s_rc, RM_OK);
            trace.info(s_brace);
        }
        return RM_OK;
    }
    if (trace.isEnabled(8)) {
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::getRouteStatistics(unsigned id, long long &creationTime, long long &lastChangeTime, long long &lastAccessTime, int &changeCount, int &accessCount)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container;
    int result = m_routes.get(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_format, m_name.c_str());
        trace.info(s_id, id);
    }
    if (result == RM_OK) {
        creationTime = container.m_creationTime;
        lastChangeTime = container.m_lastChangeTime;
        lastAccessTime = container.m_lastAccessTime;
        changeCount = container.m_changeCount;
        accessCount = container.m_accessCount;
        if (trace.isEnabled(8)) {
            trace.info(s_creationTime, creationTime);
            trace.info(s_lastChangeTime, lastChangeTime);
            trace.info(s_lastAccessTime, lastAccessTime);
            trace.info(s_changeCount, changeCount);
            trace.info(s_accessCount, accessCount);
            trace.info(s_rc, RM_OK);
            trace.info(s_brace);
        }
        return RM_OK;
    }
    if (trace.isEnabled(8)) {
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::setRouteVisible(unsigned id, int isVisible)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container;
    int result = m_routes.get(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_bool_visible, m_name.c_str());
        trace.info(s_id, id);
        trace.info(s_visible, isVisible);
    }
    if (result == RM_OK) {
        container.m_isVisible = isVisible;
        result = m_routes.set(container, id);
        if (trace.isEnabled(8)) {
            trace.info(s_rc, result);
            trace.info(s_brace);
        }
        return result;
    }
    if (trace.isEnabled(8)) {
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::setRouteTitle(unsigned id, const CHBString &title)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container;
    int result = m_routes.get(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_CHBString_title, m_name.c_str());
        trace.info(s_id, id);
        trace.info(s_title, title.c_str());
    }
    if (result == RM_OK) {
        container.m_title = title;
        result = m_routes.set(container, id);
        if (trace.isEnabled(8)) {
            trace.info(s_rc, result);
            trace.info(s_brace);
        }
        return result;
    }
    if (trace.isEnabled(8)) {
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::addRoute(unsigned id, const CNavRoute &route, const int icon, const int isVisible, const int isTrail, const CHBString &title, const int isGenerated)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container(m_config);
    container.m_id = id;
    container.m_route = route;
    container.m_icon = icon;
    container.m_title = title;
    container.m_isVisible = isVisible;
    container.m_isTrail = isTrail;
    int result = m_routes.set(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_CGNavRoute_route_Int32_icon_bool_visible_bool, m_name.c_str());
        trace.info(s_id, id);
        trace.info(s_route, route.toString().c_str());
        trace.info(s_icon, icon);
        trace.info(s_visible, isVisible);
        trace.info(s_trail, isTrail);
        trace.info(s_title, title.c_str());
        trace.info(s_generatedTitle, isGenerated);
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::addRoute(const CNavRoute &route, const int icon, const int isVisible, const int isTrail, const CHBString &title, const int generateTitle, unsigned &index)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container(m_config);
    container.m_route = route;
    container.m_icon = icon;
    container.m_title = title;
    container.m_isVisible = isVisible;
    container.m_isTrail = isTrail;
    if (generateTitle)
        container.m_title = m_config->generateTitle(container);
    if (trace.isEnabled(8)) {
        trace.info(s_route_Int32_icon_bool_visible_bool_trail_CHBStri, m_name.c_str());
        trace.info(s_route, route.toString().c_str());
        trace.info(s_icon, icon);
        trace.info(s_visible, isVisible);
        trace.info(s_trail, isTrail);
        trace.info(s_title, title.c_str());
        trace.info(s_generateTitle, generateTitle);
        trace.info(s_index, index);
        trace.info(s_brace);
    }
    return m_routes.add(container, index);
}

CGNavRouteMemory::CGNavRouteMemory(const CGNavRouteMemoryConfig *config)
    : m_config(config), m_routes(config), m_name(currentProcessName())
{
    CHBTrace trace(&s_trace);
    if (trace.isEnabled(8)) {
        trace.info(s_format_, m_name.c_str(), m_config->getId());
        trace.info(s_brace);
    }
}

int CGNavRouteMemory::removeMetaData(unsigned id, unsigned key)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container;
    int result = m_routes.get(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_UInt32_key, m_name.c_str());
        trace.info(s_id, id);
        trace.info(s_key, key);
    }
    if (result == RM_OK) {
        int index = container.m_metaData.find(key);
        if (index == -1) {
            if (trace.isEnabled(8)) {
                trace.info(s_rc_RMTypes_METADATA_NOT_FOUND);
                trace.info(s_brace);
            }
            return RM_METADATA_NOT_FOUND;
        }
        container.m_metaData.removeAt(index);
        m_routes.set(container, container.m_id);
        if (trace.isEnabled(8)) {
            trace.info(s_rc_RMTypes_OK);
            trace.info(s_brace);
        }
        return RM_OK;
    }
    return result;
}

int CGNavRouteMemory::getMetaData(unsigned id, const unsigned key, CGNavMetaDataStream &value)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container;
    int result = m_routes.get(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_UInt32_key_CHBByteStream_value, m_name.c_str());
        trace.info(s_id, id);
        trace.info(s_key, key);
    }
    if (result == RM_OK) {
        int index = container.m_metaData.find(key);
        if (index == -1) {
            if (trace.isEnabled(8)) {
                trace.info(s_rc, RM_METADATA_NOT_FOUND);
                trace.info(s_brace);
            }
            return RM_METADATA_NOT_FOUND;
        }
        value = container.m_metaData[index].m_value;
        if (trace.isEnabled(8)) {
            trace.info(s_value_size, value.size());
            trace.info(s_rc, RM_OK);
            trace.info(s_brace);
        }
        return RM_OK;
    }
    return result;
}

int CGNavRouteMemory::removeAllMetaData(unsigned id)
{
    CHBTrace trace(&s_trace);
    CGNavRouteMemoryContainer container;
    int result = m_routes.get(container, id);
    if (trace.isEnabled(8)) {
        trace.info(s_id_, m_name.c_str());
        trace.info(s_id, id);
    }
    if (result == RM_OK) {
        container.m_metaData.clear();
        m_routes.set(container, container.m_id);
        if (trace.isEnabled(8)) {
            trace.info(s_rc_RMTypes_OK);
            trace.info(s_brace);
        }
        return RM_OK;
    }
    if (trace.isEnabled(8)) {
        trace.info(s_rc, result);
        trace.info(s_brace);
    }
    return result;
}

int CGNavRouteMemory::setMetaData(unsigned id, const unsigned key, const CGNavMetaDataStream &value)
{
    CHBTrace trace(&s_trace);
    if (trace.isEnabled(8)) {
        trace.info(s_id_UInt32_key_CHBByteStream_value_, m_name.c_str());
        trace.info(s_id, id);
        trace.info(s_key, key);
        trace.info(s_value_size, value.size());
    }
    CGNavRouteMemoryContainer container;
    int result = m_routes.get(container, id);
    if (result == RM_OK) {
        container.m_metaData.set(key, value);
        result = m_routes.set(container, id);
        if (trace.isEnabled(8)) {
            trace.info(s_rc, result);
            trace.info(s_brace);
        }
        return result;
    }
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_rc, result);
        if (trace.isEnabled(64))
            trace.debug(s_brace);
    }
    return result;
}
