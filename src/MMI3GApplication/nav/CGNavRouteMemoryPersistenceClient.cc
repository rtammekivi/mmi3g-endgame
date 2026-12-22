/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CPersistenceC2Ev=0x08527134 _ZN12CPersistenceD2Ev=0x08527160 _ZN18CPersistencyClientC2Ev=0x08529de0 _ZN18CPersistencyClientD2Ev=0x08529e04 _ZN15CPersistencyKeyC1Eii=0x08084d62 _ZN15CPersistencyKeyD1Ev=0x08084da2 _ZdlPv=0x0807e414 _ZTV27CGNavRouteMemoryPersistence=0x093ff114 _ZTV33CGNavRouteMemoryPersistenceClient=0x093ff094 _ZN22CGNavRouteMemoryVectorC1Ev=0x08153ee0 _ZN22CGNavRouteMemoryVectorD1Ev=0x08153f00 _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _ZN33CGNavRouteMemoryPersistenceClientC1ERK9CHBStringR22CGNavRouteMemoryVectorS2_P22CGNavPersistenceClientiRKi=0x08158e20 _ZN33CGNavRouteMemoryPersistenceClientD1Ev=0x081592c8 _ZN33CGNavRouteMemoryPersistenceClientD0Ev=0x0815937c _ZThn4_N33CGNavRouteMemoryPersistenceClientD1Ev=0x081592bc _ZThn4_N33CGNavRouteMemoryPersistenceClientD0Ev=0x08159370 _ZThn112_N33CGNavRouteMemoryPersistenceClientD1Ev=0x081592b0 _ZThn112_N33CGNavRouteMemoryPersistenceClientD0Ev=0x08159364 */
#pragma interface "CGNavRouteMemoryPersistenceClient.cc"
#include "CMostProperty.h"
#include "CGNavRouteMemoryPersistenceClient.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6dc20");
extern const char s_PersistencySysCtrl[] __asm__("s_093ff140");
extern const char s_requestProfileData_setId_majorversion_minorversi[] __asm__("s_093ff1dc");
extern const char s_requestStoreGeneralPersistency_rolename[] __asm__("s_093ff22c");
extern const char s_requestStoreProfilePersistency_rolename[] __asm__("s_093ff258");
extern const char s_roleName_write[] __asm__("s_093ff294");
extern const char s_requestGeneralData_setId_majorversion_minorversi[] __asm__("s_093ff2b0");
extern const char s_no_data_available[] __asm__("s_093ff300");
extern const char s_data_available_size_magicNumber[] __asm__("s_093ff314");
extern const char s_Magic_numbers_do_not_match_expect_received[] __asm__("s_093ff33c");
extern const char s_addItem_index[] __asm__("s_093ff370");
extern const char s_Ignored_item_with_index[] __asm__("s_093ff384");

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

CGNavRouteMemoryPersistenceClient::CGNavRouteMemoryPersistenceClient(const CHBString &name, CGNavRouteMemoryVector &routes, const CHBString &role, CGNavPersistenceClient *const listener, int magicNumber, const int &user)
    : m_name(name), m_role(role), m_user(user), m_routes(routes), m_listener(listener), m_expected(0), m_magicNumber(magicNumber), m_proxy(CPersistencyProxy::get(s_PersistencySysCtrl)), m_received(0)
{
    m_proxy->registerRole(m_role);
}

CGNavRouteMemoryPersistenceClient::~CGNavRouteMemoryPersistenceClient()
{
    m_proxy->unregisterRole(m_role);
    CPersistencyProxy::release(s_PersistencySysCtrl);
}

void CGNavRouteMemoryPersistenceClient::requestProfileData(const unsigned char &setId, const CPersistenceVersion &version, const CMostPayload &data)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_requestProfileData_setId_majorversion_minorversi, setId, version.majorVersion, version.minorVersion, data.size()));
}

void CGNavRouteMemoryPersistenceClient::requestStoreGeneralPersistency()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_requestStoreGeneralPersistency_rolename, m_role.c_str()));
    responseStoreGeneralPersistency(m_role);
}

void CGNavRouteMemoryPersistenceClient::requestStoreProfilePersistency()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_requestStoreProfilePersistency_rolename, m_role.c_str()));
    responseStoreProfilePersistency(m_role);
}

void CGNavRouteMemoryPersistenceClient::write()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_roleName_write, m_name.c_str(), m_role.c_str()));
    {
        CMostPayload data;
        data << (unsigned)m_routes.count();
        data << m_magicNumber;
        m_proxy->requestWrite(this, m_role, 1, CPersistencyKey(1, 1), data, 1, m_user);
    }
    for (int i = 0; i < m_routes.count(); i++) {
        CMostPayload data;
        data << m_routes[i];
        m_proxy->requestWrite(this, m_role, (unsigned char)(i + 2), CPersistencyKey(1, 1), data, 1, m_user);
    }
    m_listener->processPersistenceEvent(0, 1);
}

void CGNavRouteMemoryPersistenceClient::requestGeneralData(const unsigned char &setId, const CPersistenceVersion &version, const CMostPayload &data)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_requestGeneralData_setId_majorversion_minorversi, setId, version.majorVersion, version.minorVersion, data.size()));
    if (setId == 0) {
        TRACE_DEBUG((s_no_data_available));
        m_routes.clear();
        m_listener->processPersistenceEvent(0, 0);
    } else if (setId == 1) {
        CMostPayload &stream = const_cast<CMostPayload &>(data);
        unsigned long size;
        unsigned long magicNumber;
        stream >> size;
        stream >> magicNumber;
        TRACE_DEBUG((s_data_available_size_magicNumber, size, magicNumber));
        if (magicNumber != m_magicNumber) {
            TRACE_DEBUG((s_Magic_numbers_do_not_match_expect_received, m_magicNumber, magicNumber));
            m_routes.clear();
            m_listener->processPersistenceEvent(0, 0);
        } else if (size == 0) {
            m_routes.clear();
            m_listener->processPersistenceEvent(0, 0);
        } else {
            m_expected = size;
            m_items.clear();
            m_items.resize(size, CGNavRouteMemoryContainer());
        }
    } else {
        addItem(setId - 2, data);
    }
}

void CGNavRouteMemoryPersistenceClient::addItem(unsigned index, const CMostPayload &data)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_addItem_index, index));
    if (index < m_expected) {
        CGNavRouteMemoryContainer container;
        const_cast<CMostPayload &>(data) >> container;
        m_items[index] = container;
        if (++m_received == m_expected) {
            m_routes = m_items;
            m_items.clear();
            m_listener->processPersistenceEvent(0, 0);
        }
    } else {
        trace.warning(s_Ignored_item_with_index, index);
    }
}
