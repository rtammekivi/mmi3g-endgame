/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV12CGNavAppLDSM=0x093fbd20 _ZN10CGNavAppSMC2EP12CGNavAppBase=0x08150b8c _ZN19CGNavAppLDInterfaceC2Ev=0x0814d4d8 _ZN7CHBListI19CNavLastDestinationEC1Ev=0x08131134 _ZN7CHBListI19CNavLastDestinationEC1ERKS1_=0x0814df70 _ZN7CHBListI19CNavLastDestinationED1Ev=0x081310c0 _ZN7CHBListI19CNavLastDestinationEixEi=0x0814d668 _ZN7CHBListI19CNavLastDestinationE6removeEii=0x0814e004 _ZN7CHBListI19CNavLastDestinationE6appendERKS0_=0x08133150 _ZN7CHBListI19CNavLastDestinationE6insertEiiPKS0_=0x08132fe4 _ZN7CHBListI19CNavLastDestinationE5clearEv=0x0814ea68 _ZN7CHBListI23CNavLastDestinationItemEC1Ev=0x0814d510 _ZN7CHBListI23CNavLastDestinationItemED1Ev=0x0814d5a4 _ZN7CHBListI23CNavLastDestinationItemE6appendERKS0_=0x0814ed20 _ZN23CNavLastDestinationItemC1Ev=0x0833a4a4 _ZN23CNavLastDestinationItemD1Ev=0x0833a4e0 _ZN19CNavLastDestinationC1ERKjRK19CNavLocationDetails=0x08131154 _ZN19CNavLastDestinationD1Ev=0x0812fe48 _ZN31CGNavPersistentLastDestinationsC1EP7CHBListI19CNavLastDestinationERK9CHBStringP20IPNavPersistenceCtrl=0x0814d5fc _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN12CGNavAppLDSMC1EPKPK13SNavLDElementiP12CGNavAppBasePF9CHBStringRK19CNavLocationDetailsE=0x0814d7e4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGNavAppLDSM.h"

extern template class CHBList<CNavLastDestination>;
extern template class CHBList<CNavLastDestinationItem>;

extern const CHBTraceInfo s_trace __asm__("d_09a6db34");
extern const char s_Can_t_create_a_name_for_this_location[] __asm__("s_093fbde4");
extern const char s_LastDestinations[] __asm__("s_093fbe24");
extern const char s_CGNavAppLDSM_created_mMaxListSize[] __asm__("s_093fbe38");
extern const char s_Replacing_entry[] __asm__("s_093fbe60");
extern const char s_Could_not_replace_entry_with_id[] __asm__("s_093fbe74");
extern const char s_getDestination_id[] __asm__("s_093fbe98");
extern const char s_Warning_GetDestination_Can_t_find_id[] __asm__("s_093fbeb0");
extern const char s_format[] __asm__("s_093fbedc");
extern const char s_format_[] __asm__("s_093fbee0");
extern const char s_format__[] __asm__("s_093fbee4");
extern const char s_getLastDestinationDescription_index[] __asm__("s_093fbee8");
extern const char s_Warning_getLastDestinationDescription_Wrong_inde[] __asm__("s_093fbf14");
extern const char s_deleteStart[] __asm__("s_093fbf5c");
extern const char s_deleteFound[] __asm__("s_093fbf78");
extern const char s_deleteNotFound[] __asm__("s_093fbf90");
extern const char s_IPNavPersistenceCtrlClient_processEvent_called[] __asm__("s_093fbfc0");
extern const char s_Receveid_EVENT_DATA_READ[] __asm__("s_093fbff4");
extern const char s_No_persistence_data_read[] __asm__("s_093fc010");
extern const char s_format___[] __asm__("s_093fc02c");
extern const char s_Adding_location_id[] __asm__("s_093fc030");
extern const char s_replaceAll[] __asm__("s_093fc04c");
extern const char s_getAll[] __asm__("s_093fc058");
extern const char s_addDestination_r_title[] __asm__("s_093fc060");
extern const char s_Removing_entry[] __asm__("s_093fc080");
extern const char s_Removing_last_element_as_list_size_is_at_is_maxi[] __asm__("s_093fc094");
extern const char s_deleteAll[] __asm__("s_093fc0c8");
extern const char s_updating_LD_List[] __asm__("s_093fc0d4");

static inline int isBlank(const CHBString &text) { return text.isEmpty(); }

static inline int startZero(unsigned x)
{
    if (x)
        return 0;
    return 0;
}

CGNavAppLDSM::CGNavAppLDSM(const SNavLDElement *const *defaultDestinations, int maxListSize, CGNavAppBase *app, CNavLocationNameFunction createName)
    : CGNavAppSM(app), m_persistentDestinations(&m_destinations, s_LastDestinations, m_app->persistenceCtrl()), m_maxListSize(maxListSize), m_lastId(0), m_defaultDestinations(defaultDestinations), m_createName(createName)
{
    CHBTrace trace(&s_trace);
    m_app->persistenceCtrl()->addClient(this);
    TRACE_DEBUG((s_CGNavAppLDSM_created_mMaxListSize, m_maxListSize));
}

CHBString CGNavAppLDSM::createName(const CNavLocationDetails &location) const
{
    if (m_createName)
        return m_createName(location);
    return s_Can_t_create_a_name_for_this_location;
}

void CGNavAppLDSM::replaceDestination(const unsigned &id, const CNavLocationDetails &location, const CHBString &title)
{
    CHBTrace trace(&s_trace);
    CNavLocationDetails details(location);
    if (isBlank(title)) {
        if (isBlank(details.getTitle()))
            details.setTitle(createName(details));
    } else {
        if (isBlank(details.getTitle()))
            details.setTitle(title);
    }
    for (int i = 0; i < m_destinations.count(); i++) {
        if (m_destinations[i].getId() == id) {
            TRACE_DEBUG((s_Replacing_entry, i));
            m_destinations[i] = CNavLastDestination(id, details);
            m_app->onDestinationResult(33, 0, id);
            return;
        }
    }
    TRACE_DEBUG((s_Could_not_replace_entry_with_id, id));
    m_app->onDestinationResult(33, 1, id);
}

void CGNavAppLDSM::getDestination(unsigned id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_getDestination_id, id));
    for (int i = 0; i < m_destinations.count(); i++) {
        if (m_destinations[i].getId() == id) {
            m_app->onDestination(0, m_destinations[i].getDetails());
            return;
        }
    }
    trace.warning(s_Warning_GetDestination_Can_t_find_id, id);
    m_app->onDestination(1, CNavLocationDetails());
}

void CGNavAppLDSM::deleteDestination(unsigned id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_deleteStart, id));
    int i = 0;
    if (startZero(id) < m_destinations.count()) {
        do {
            if (m_destinations[i].getId() == id) {
                TRACE_DEBUG((s_deleteFound, i));
                goto found;
            }
            i++;
        } while (i < m_destinations.count());
    }
    trace.warning(s_deleteNotFound, id);
    m_app->onDestinationResult(31, 1, id);
    goto done;
found:
    m_destinations.remove(i, i);
    updateList(1);
    m_app->onDestinationResult(31, 0, id);
done:
    ;
}

CHBString createLocationName(const CNavLocationDetails &location)
{
    CNavLocation ld(location.getDescription().withoutPercent());
    CHBString street;
    CHBString town;
    CHBString country;
    CHBString text;
    if (ld.getCountryAbbreviation(text))
        country = text + s_format;
    if (ld.getStreet(text)) {
        street = text;
        if (ld.getHouseNumber(text))
            street.append(s_format_ + text);
        if (ld.getHouseNumberRange(text))
            street.append(s_format_ + text);
    }
    if (ld.getCrossing(text))
        street = text;
    if (ld.getTown(text)) {
        town = text;
        if (ld.getPostalCode(text))
            town = text + s_format_ + town;
    } else if (ld.getPostalCode(text)) {
        town = text;
    }
    if (!street.isEmpty() && !town.isEmpty())
        return country + street + s_format__ + town;
    if (street.isEmpty())
        return country + town;
    return country + street;
}

CNavLocation CGNavAppLDSM::getLastDestinationDescription(unsigned index)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_getLastDestinationDescription_index, index));
    if (index < m_destinations.count())
        return m_destinations[index].getDetails().getDetails();
    trace.warning(s_Warning_getLastDestinationDescription_Wrong_inde);
    CNavLocation empty;
    return empty;
}

void CGNavAppLDSM::processEvent(IPNavPersistenceCtrl *ctrl, int event)
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_IPNavPersistenceCtrlClient_processEvent_called));
    if (event == 1) {
        TRACE_DEBUG((s_Receveid_EVENT_DATA_READ));
        for (int i = 0; i < m_destinations.count(); i++) {
            if (m_lastId < m_destinations[i].getId())
                m_lastId = m_destinations[i].getId();
        }
        updateList(0);
    }
    int isUnread = event == 0 || event == 2;
    if (isUnread) {
        TRACE_DEBUG((s_No_persistence_data_read));
        if (m_defaultDestinations) {
            int i;
            for (i = 0; m_defaultDestinations[i]; i++) {
                CNavLocation ld(m_defaultDestinations[i]);
                CNavLocationDetails location(ld, s_format___);
                location.setTitle(createName(location));
                m_destinations.append(CNavLastDestination(i, location));
                TRACE_DEBUG((s_Adding_location_id, location.toString().c_str(), i));
            }
            m_lastId = i - 1;
        }
        updateList(1);
    }
}

void CGNavAppLDSM::replaceAll(const CHBList<CNavLastDestination> &destinations)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_replaceAll));
    CHBList<CNavLastDestination> list(destinations);
    for (int i = 0; i < list.count(); i++) {
        CNavLocationDetails details(list[i].getDetails());
        if (isBlank(details.getTitle()))
            details.setTitle(createName(details));
        CNavLastDestination &destination = list[i];
        destination = CNavLastDestination(list[i].getId(), details);
    }
    if (m_destinations.count())
        m_destinations.remove(0, m_destinations.count() - 1);
    m_lastId = 0;
    for (int i = 0; i < list.count(); i++) {
        m_destinations.append(CNavLastDestination(list[i].getId(), list[i].getDetails()));
        if (list[i].getId() > m_lastId)
            m_lastId = list[i].getId();
    }
    updateList(1);
    m_app->onDestinationResult(80, 0, m_lastId);
}

void CGNavAppLDSM::getAll()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_getAll));
    CHBList<CNavLastDestination> list;
    for (int i = 0; i < m_destinations.count(); i++)
        list.append(CNavLastDestination(m_destinations[i].getId(), m_destinations[i].getDetails()));
    m_app->onAllDestinations(0, list);
}

void CGNavAppLDSM::addDestination(const CNavLocationDetails &location, const CHBString &title, int isNotified)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_addDestination_r_title, location.toString().c_str(), title.c_str()));
    CNavLocationDetails details(location);
    if (isBlank(title)) {
        if (isBlank(details.getTitle()))
            details.setTitle(createName(details));
    } else {
        if (isBlank(details.getTitle()))
            details.setTitle(title);
    }
    for (int i = 0; i < m_destinations.count(); i++) {
        if (details.isSamePlace(m_destinations[i].getDetails())) {
            TRACE_DEBUG((s_Removing_entry, i));
            m_destinations.remove(i, i);
            break;
        }
    }
    if (m_destinations.count() == m_maxListSize) {
        TRACE_DEBUG((s_Removing_last_element_as_list_size_is_at_is_maxi));
        m_destinations.remove(m_maxListSize - 1, m_maxListSize - 1);
    }
    {
        CNavLastDestination destination(++m_lastId, details);
        m_destinations.insert(0, 1, &destination);
    }
    updateList(1);
    if (isNotified)
        m_app->onDestinationResult(29, 0, m_lastId);
}

void CGNavAppLDSM::deleteAll()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_deleteAll));
    m_destinations.clear();
    updateList(1);
    m_app->onDestinationResult(30, 0, 0);
}

void CGNavAppLDSM::updateList(int isStored)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_updating_LD_List));
    CHBList<CNavLastDestinationItem> items;
    for (int i = 0; i < m_destinations.count(); i++) {
        CNavLastDestinationItem item;
        item.m_title = m_destinations[i].getDetails().getTitle();
        item.m_id = m_destinations[i].getId();
        items.append(item);
    }
    m_app->onDestinationListChanged(items);
    if (isStored && m_app->persistenceCtrl()->isLoaded())
        m_app->persistenceCtrl()->store();
}
