/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: fopen=0x0804b778 fwrite=0x0804c5e8 fclose=0x0804b98c strlen=0x0804cc08 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN14CSGNavListenerC2Ev=0x08178e28 _ZN15CGSNavAppAccessC1Ei=0x08dbfa20 _ZN19CGSNavAppAccessDataC2Ev=0x08dbf0ac _ZN22CGSNavAppAccessCommandC1Ei=0x08dbf8bc _ZN22CGSNavDestinationNamesC1Ev=0x0814d510 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV15CGSNavAppAccess=0x098506bc */
#include "CGSNavAppAccess.h"
#include "CSGNavEvents.h"

struct FILE;
extern "C" {
FILE *fopen(const char *name, const char *mode);
unsigned fwrite(const void *data, unsigned size, unsigned count, FILE *file);
int fclose(FILE *file);
unsigned strlen(const char *text);
}
CHBString &replaceAll(CHBString &text, const CHBString &from, const CHBString &to) __asm__("FUN_08078e7c");

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9d0");
extern const char fileInfoText[] __asm__("s_09850714");
extern const char formatSml[] __asm__("s_0985073c");
extern const char destinationsFormat[] __asm__("s_0985076c");
extern const char activeText[] __asm__("s_09850798");
extern const char notActiveText[] __asm__("s_098507a0");
extern const char guidanceStateFormat[] __asm__("s_098507ac");
extern const char createFileFormat[] __asm__("s_09850830");
extern const char emptyText[] __asm__("s_0985084c");
extern const char writeMode[] __asm__("s_09850850");
extern const char fileHeaderFormat[] __asm__("s_09850854");
extern const char idFormat[] __asm__("s_09850888");
extern const char nameStart[] __asm__("s_0985088c");
extern const char quote[] __asm__("s_09850890");
extern const char escapedQuote[] __asm__("s_09850894");
extern const char nameEnd[] __asm__("s_09850898");
extern const char writeFormat[] __asm__("s_0985089c");
extern const char lastDestinationsEventText[] __asm__("s_0985091c");
extern const GSNavAppAccessCallback attachCallback __asm__("d_09850814");

CGSNavAppAccess::CGSNavAppAccess(int id)
    : m_attachCommand(id), m_proxy(0), m_isGuidanceActive(0), m_remainingDestinations(0), m_currentDestinations(0), m_destination(0)
{
    m_attachCommand.connect(this, attachCallback, 0, 0);
}

void CGSNavAppAccess::attach()
{
    m_proxy = m_proxyReference.proxy();
    if (m_proxy) {
        m_proxy->requestNotification(0xc000002e, this);
        m_proxy->requestNotification(0xc0000040, this);
        m_proxy->requestNotification(0xc0000009, this);
        m_proxy->requestNotification(0xc000002a, this);
        m_proxy->requestNotification(0xc0000001, this);
        m_proxy->requestNotification(0xc000003f, this);
    }
}

void CGSNavAppAccess::getLastDestinationsFileInfo()
{
    CHBTrace trace(&traceInfo);
    trace.info(fileInfoText);
    m_fileInfo.set(m_path + m_name, 0, formatSml);
}

void CGSNavAppAccess::updateCurrentRoute()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    const CNavRoute &route = m_proxy->getRG_CurrentRoute(state);
    if (state == 2) {
        m_currentDestinations = route.size();
        SGSNavRange range = {0, 0};
        range.m_remaining = m_currentDestinations - m_remainingDestinations;
        range.m_last = m_currentDestinations - 1;
        m_destinationRange.set(range);
        trace.info(destinationsFormat, m_remainingDestinations, m_currentDestinations);
    }
}

void CGSNavAppAccess::updateRemainingRoute()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    const CNavRoute &route = m_proxy->getRIC_Route(state);
    if (state == 2) {
        m_remainingDestinations = route.size();
        SGSNavRange range = {0, 0};
        range.m_remaining = m_currentDestinations - m_remainingDestinations;
        range.m_last = m_currentDestinations - 1;
        m_destinationRange.set(range);
        trace.info(destinationsFormat, m_remainingDestinations, m_currentDestinations);
    }
}

void CGSNavAppAccess::updateGuidanceState()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    m_isGuidanceActive = m_proxy->getRG_IsActive(state);
    if (state == 2) {
        trace.info(guidanceStateFormat, m_isGuidanceActive ? activeText : notActiveText);
        if (!m_isGuidanceActive)
            m_currentDestinations = 0;
        m_guidanceState.set(m_isGuidanceActive);
    }
}

void CGSNavAppAccess::createLastDestinationsFile()
{
    CHBTrace trace(&traceInfo);
    trace.info(createFileFormat, m_name.c_str());
    if (m_lastDestinations.count() > 0) {
        CHBString line(emptyText);
        unsigned i = 0;
        FILE *file = fopen((m_path + m_name).c_str(), writeMode);
        if (file) {
            line.format(fileHeaderFormat, m_language.c_str());
            fwrite(line.c_str(), strlen(line.c_str()), 1, file);
            line = emptyText;
            unsigned count = m_lastDestinations.count();
            for (; i < count; i++) {
                if (line.format(idFormat, m_lastDestinations[i].m_id) == 1) {
                    line.append(nameStart);
                    replaceAll(m_lastDestinations[i].m_name, quote, escapedQuote);
                    line.append(m_lastDestinations[i].m_name);
                    line.append(nameEnd);
                }
                trace.info(writeFormat, line.c_str(), i);
                fwrite(line.c_str(), strlen(line.c_str()), 1, file);
                line = emptyText;
            }
            fclose(file);
        }
    }
}

void CGSNavAppAccess::processEvent(const CNavCtrlEvent &event)
{
    CHBTrace trace(&traceInfo);
    const SGSNavEventResult &result = reinterpret_cast<const SGSNavEventResult &>(event.m_0[5]);
    if (event.m_id == 0xc0000040)
        updateRemainingRoute();
    if (event.m_id == 0xc0000009)
        updateCurrentRoute();
    if (event.m_id == 0x80000009)
        m_vicinity.set(&m_vicinityLocation);
    if (event.m_id == 0xc0000001)
        updateGuidanceState();
    if (event.m_id == 0xc000002e && m_proxy) {
        trace.info(lastDestinationsEventText);
        m_lastDestinations = m_proxy->getDM_LastDestinations();
    }
    if (result.m_id == 0x80000005 && m_proxy) {
        int state;
        const CNavLocationDetails &details = m_proxy->getLD_Details(state);
        if (state == 2) {
            m_vicinityLocation = details.getDescription();
            m_proxy->requestRI_SetLocation(this, details, 1);
        }
    }
    if (result.m_id == 0xc000002a && m_proxy) {
        int state;
        const int &metricSystem = m_proxy->getETC_MetricSystem(state);
        if (state == 2)
            m_metricSystem.set(metricSystem);
    }
}
