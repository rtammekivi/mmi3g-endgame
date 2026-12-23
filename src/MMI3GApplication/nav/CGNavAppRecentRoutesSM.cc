/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZThn8_N22CGNavAppRecentRoutesSM10replaceAllERK18CNavNumberedRoutes=0x08daaa24 _ZThn8_N22CGNavAppRecentRoutesSM12replaceRouteERKiRK9CNavRouteRK9CHBString=0x08da9f88 _ZThn8_N22CGNavAppRecentRoutesSM8addRouteERK9CNavRouteRK9CHBStringi=0x08daaeb4 _ZTV22CGNavAppRecentRoutesSM=0x0984df4c _ZN12CGNavAppRRSMC2Ev=0x08136afc _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationD1Ev=0x080ff20c _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavNumberedRouteC1ERKiRK9CNavRoute=0x08131170 _ZN17CNavNumberedRouteD1Ev=0x0812755c _ZN18CGNavAppRouteTitleC1Ev=0x0833a4a4 _ZN18CGNavAppRouteTitleD1Ev=0x0833a4e0 _ZN18CNavNumberedRoutesC1ERKS_=0x0816ff30 _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN19CGNavAppRouteTitlesC1Ev=0x0814d510 _ZN19CGNavAppRouteTitlesD1Ev=0x0814d5a4 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN22CGNavAppRecentRoutesSMC1EPKPK13SNavLDElementiP12CGNavAppImplPF9CHBStringRK9CNavRouteEi=0x08da9e08 _ZN23CGNavAppRecentRouteListC1Ev=0x08da9b94 _ZN24CGNavAppPersistentRoutesC1EP23CGNavAppRecentRouteListRK9CHBStringP19CGNavAppPersistence=0x08da9dcc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 */
#include "CGNavAppRecentRoutesSM.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f964");
extern const char noNameText[] __asm__("s_0984dfe4");
extern const char recentRoutesName[] __asm__("s_0984e020");
extern const char createdFormat[] __asm__("s_0984e030");
extern const char replacingFormat[] __asm__("s_0984e058");
extern const char notReplacedFormat[] __asm__("s_0984e06c");
extern const char getRouteFormat[] __asm__("s_0984e090");
extern const char routeNotFoundFormat[] __asm__("s_0984e0a0");
extern const char deleteRouteFormat[] __asm__("s_0984e0f0");
extern const char deleteEntryFormat[] __asm__("s_0984e104");
extern const char deleteNotFoundFormat[] __asm__("s_0984e11c");
extern const char getAllText[] __asm__("s_0984e144");
extern const char replaceAllText[] __asm__("s_0984e14c");
extern const char persistenceEventText[] __asm__("s_0984e158");
extern const char dataReadText[] __asm__("s_0984e18c");
extern const char noDataReadText[] __asm__("s_0984e1a8");
extern const char emptyText[] __asm__("s_0984e1c4");
extern const char addingFormat[] __asm__("s_0984e1c8");
extern const char addRouteFormat[] __asm__("s_0984e1dc");
extern const char removingFormat[] __asm__("s_0984e1ec");
extern const char removingLastText[] __asm__("s_0984e200");
extern const char deleteAllText[] __asm__("s_0984e234");
extern const char updateText[] __asm__("s_0984e240");

#define TRACE_DEBUG(trace, ...) \
    if ((trace).isEnabled(64)) \
    (trace).debug(__VA_ARGS__)

inline int isEither(int value, int first, int second)
{
    return value == first || value == second;
}

inline int isBlank(const CHBString &text)
{
    return text.length() == 0;
}

CHBString CGNavAppRecentRoutesSM::createName(const CNavRoute &route)
{
    if (m_createName)
        return m_createName(route);
    return CHBString(noNameText);
}

CGNavAppRecentRoutesSM::CGNavAppRecentRoutesSM(const SNavLDElement *const *defaults, int maxCount, CGNavAppImpl *ctrl, GNavAppRouteNameFunction createName, int options)
    : CGNavAppStateMachine(ctrl), m_persistentRoutes(&m_routes, CHBString(recentRoutesName), m_ctrl->getPersistence()), m_maxCount(maxCount), m_highestId(0),
      m_defaults(defaults), m_createName(createName), m_options(options)
{
    CHBTrace trace(&traceInfo);
    m_ctrl->getPersistence()->addClient(this);
    TRACE_DEBUG(trace, createdFormat, m_maxCount);
}

void CGNavAppRecentRoutesSM::replaceRoute(const int &id, const CNavRoute &route, const CHBString &title)
{
    CHBTrace trace(&traceInfo);
    CNavRoute copy(route);
    if (title.isEmpty()) {
        if (isBlank(copy.getName()))
            copy.setName(createName(copy));
    } else {
        if (isBlank(copy.getName()))
            copy.setName(title);
    }
    for (int i = 0; i < m_routes.count(); i++) {
        if (m_routes.at(i).getId() == id) {
            TRACE_DEBUG(trace, replacingFormat, i);
            m_routes.at(i) = copy;
            m_ctrl->sendDM_Result(27, 0, id);
            return;
        }
    }
    TRACE_DEBUG(trace, notReplacedFormat, id);
    m_ctrl->sendDM_Result(27, 1, id);
}

void CGNavAppRecentRoutesSM::getRoute(int id)
{
    CHBTrace trace(&traceInfo);
    TRACE_DEBUG(trace, getRouteFormat, id);
    for (int i = 0; i < m_routes.count(); i++) {
        if (m_routes.at(i).getId() == id) {
            const CNavRoute &route = m_routes.at(i);
            m_ctrl->sendDM_RecentRoutes_GetResult(0, route);
            return;
        }
    }
    trace.warning(routeNotFoundFormat, id);
    m_ctrl->sendDM_RecentRoutes_GetResult(1, CNavRoute());
}

void CGNavAppRecentRoutesSM::deleteRoute(int id)
{
    CHBTrace trace(&traceInfo);
    TRACE_DEBUG(trace, deleteRouteFormat, id);
    int isFound = 0;
    int i;
    for (i = 0; i < m_routes.count(); i++) {
        if (m_routes.at(i).getId() == id) {
            TRACE_DEBUG(trace, deleteEntryFormat, i);
            m_routes.remove(i, i);
            isFound = 1;
            break;
        }
    }
    if (!isFound) {
        trace.warning(deleteNotFoundFormat, id);
        m_ctrl->sendDM_Result(4, 1, id);
    } else {
        updateList(1);
        m_ctrl->sendDM_Result(4, 0, id);
    }
}

void CGNavAppRecentRoutesSM::getAll()
{
    CHBTrace trace(&traceInfo);
    trace.info(getAllText);
    CNavNumberedRoutes routes;
    for (int i = 0; i < m_routes.count(); i++) {
        const CNavRoute &first = m_routes.at(i);
        int id = first.getId();
        const CNavRoute &route = m_routes.at(i);
        routes.append(CNavNumberedRoute(id, route));
    }
    m_ctrl->sendDM_RecentRoutes_GetAllResult(0, routes);
}

void CGNavAppRecentRoutesSM::replaceAll(const CNavNumberedRoutes &routes)
{
    CHBTrace trace(&traceInfo);
    TRACE_DEBUG(trace, replaceAllText);
    int i;
    CNavNumberedRoutes copy(routes);
    for (i = 0; i < copy.count(); i++) {
        CNavRoute route(copy.entry(i).route());
        if (isBlank(route.getName()))
            route.setName(createName(route));
        CNavNumberedRoute &entry = copy.entry(i);
        entry = CNavNumberedRoute(copy.entry(i).id(), route);
    }
    if (m_routes.count())
        m_routes.remove(0, m_routes.count() - 1);
    m_highestId = 0;
    for (i = 0; i < copy.count(); i++) {
        const CNavRoute &next = copy.entry(i).route();
        m_routes.append(next);
        if (copy.entry(i).route().getId() > m_highestId)
            m_highestId = copy.entry(i).route().getId();
    }
    updateList(1);
    m_ctrl->sendDM_Result(82, 0, m_highestId);
}

void CGNavAppRecentRoutesSM::processPersistenceEvent(CGNavAppPersistence *store, int event)
{
    CHBTrace trace(&traceInfo);
    CHBString name;
    TRACE_DEBUG(trace, persistenceEventText);
    if (event == 1) {
        TRACE_DEBUG(trace, dataReadText);
        for (int i = 0; i < m_routes.count(); i++) {
            m_routes.at(i).setId(i);
            if (m_highestId < m_routes.at(i).getId())
                m_highestId = m_routes.at(i).getId();
        }
        updateList(0);
    }
    if (isEither(event, 0, 2)) {
        TRACE_DEBUG(trace, noDataReadText);
        if (m_defaults) {
            int i;
            for (i = 0; m_defaults[i]; i++) {
                CNavLocation location(m_defaults[i]);
                CNavRouteOption options;
                CNavRoute route(CNavLocationDetails(location, CHBString(emptyText)), options);
                route.setName(createName(route));
                route.setId(i);
                m_routes.append(route);
                TRACE_DEBUG(trace, addingFormat, route.toString().c_str());
            }
            m_highestId = i - 1;
        }
        updateList(1);
    }
}

void CGNavAppRecentRoutesSM::addRoute(const CNavRoute &route, const CHBString &title, int isStored)
{
    CHBTrace trace(&traceInfo);
    TRACE_DEBUG(trace, addRouteFormat, route.toString().c_str());
    for (int i = 0; i < m_routes.count(); i++) {
        if (m_routes.at(i) == route) {
            TRACE_DEBUG(trace, removingFormat, i);
            m_routes.remove(i, i);
            break;
        }
    }
    if (m_routes.count() == m_maxCount) {
        TRACE_DEBUG(trace, removingLastText);
        m_routes.remove(m_maxCount - 1, m_maxCount - 1);
    }
    CNavRoute copy(route);
    if (title.length() == 0) {
        CHBString name = createName(route);
        if (name.length() != 0)
            copy.setName(name);
    } else {
        copy.setName(title);
    }
    if (!copy.getId())
        copy.setId(++m_highestId);
    m_routes.insert(0, 1, &copy);
    updateList(1);
    if (isStored)
        m_ctrl->sendDM_Result(28, 0, copy.getId());
}

void CGNavAppRecentRoutesSM::deleteAll()
{
    CHBTrace trace(&traceInfo);
    TRACE_DEBUG(trace, deleteAllText);
    m_routes.clear();
    updateList(1);
    m_ctrl->sendDM_Result(5, 0, 0);
}

void CGNavAppRecentRoutesSM::updateList(int isStored)
{
    CHBTrace trace(&traceInfo);
    TRACE_DEBUG(trace, updateText);
    CGNavAppRouteTitles titles;
    for (int i = 0; i < m_routes.count(); i++) {
        CGNavAppRouteTitle title;
        title.m_name = m_routes.at(i).getName();
        title.m_id = m_routes.at(i).getId();
        titles.append(title);
    }
    m_ctrl->setDM_RecentRoutes_List(titles);
    if (isStored && m_ctrl->getPersistence()->isLoaded())
        m_ctrl->getPersistence()->store();
}
