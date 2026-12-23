/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sscanf=0x0804b4d8 _ZN12CGSNavLiDataC2Ev=0x08dc2fc4 _ZN12CGSNavLiDataD2Ev=0x08dc3028 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN12CNavLocationD2Ev=0x080ff20c _ZN14CGSNavLiEventsC1EP8CGSNavLI=0x08dc3798 _ZN14CGSNavLiEventsD1Ev=0x08dc36b0 _ZN14CNavStringListC1ERKS_=0x0806c508 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CGSNavLiCommandC1Ei=0x08dc32c8 _ZN15CGSNavLiCommandD1Ev=0x08dc308c _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN18CGSNavTownLocationC1Ev=0x08dc0acc _ZN19CGSNavStateLocationC1ERK12CNavLocation=0x08dbb924 _ZN20CGSNavDetailLocationC1ERK12CNavLocation=0x08dc3454 _ZN21CGSNavCountryLocationC1ERK12CNavLocation=0x08dc2b8c _ZN8CGSNavLIC1Ei=0x08dc475c _ZN8CGSNavLID1Ev=0x08dc36cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavLI.h"

extern "C" int sscanf(const char *text, const char *format, ...);

extern const CHBTraceInfo traceInfo __asm__("d_09d0fa3c");
extern const char detailsFormat[] __asm__("s_09850f8c");
extern const char infoFormat[] __asm__("s_09850fac");
extern const char countFormat[] __asm__("s_09850fc4");
extern const char transformationFormat[] __asm__("s_09850fcc");
extern const char emptyText[] __asm__("s_0985102c");
extern const char receiveFileFormat[] __asm__("s_09851058");
extern const char infoRequest[] __asm__("s_09851068");
extern const GSNavLiCallback inputModeCallback __asm__("d_0985106c");
extern const GSNavLiCallback detailsCallback __asm__("d_09851074");
extern const GSNavLiCallback speakableContentCallback __asm__("d_09851094");
extern const GSNavLiCallback locationTextsCallback __asm__("d_0985109c");
extern const GSNavLiCallback originCallback __asm__("d_098510a4");
extern const GSNavLiCallback transformationCallback __asm__("d_098510ac");
extern const GSNavLiCallback valueListCallback __asm__("d_098510b4");
extern const GSNavLiCallback fullMatchCallback __asm__("d_098510bc");
extern const GSNavLiCallback refinementCallback __asm__("d_098510c4");
extern const GSNavLiCallback invalidCallback __asm__("d_098510cc");
extern const GSNavLiCallback attachCallback __asm__("d_098510d4");

CGSNavLI::CGSNavLI(int id)
    : m_attachCommand(id), m_88(0), m_proxy(0), m_criterion(0), m_matchResult(0), m_index(0), m_events(this), m_mode(0), m_isTownMissing(0),
      m_isTownRequested(0)
{
    m_events.connect(0x80000006, speakableContentCallback);
    m_events.connect(0x8000000e, locationTextsCallback);
    m_events.connect(0x80000003, detailsCallback);
    m_events.connect(0x8000000d, originCallback);
    m_events.connect(0x8000000a, transformationCallback);
    m_events.connect(0x80000000, valueListCallback);
    m_handlers[0].m_callback = fullMatchCallback;
    m_handlers[1].m_callback = fullMatchCallback;
    m_handlers[2].m_callback = refinementCallback;
    m_handlers[3].m_callback = invalidCallback;
    m_handlers[4].m_callback = invalidCallback;
    m_attachCommand.connect(this, attachCallback, 0, 0);
}

CGSNavLI::~CGSNavLI()
{
    m_handlers[0].m_callback = 0;
    m_handlers[1].m_callback = 0;
    m_handlers[2].m_callback = 0;
    m_handlers[3].m_callback = 0;
    m_handlers[4].m_callback = 0;
    m_proxy = 0;
}

void CGSNavLI::removeLast()
{
    m_townLocation.removeAt(m_townLocation.size() - 1);
    m_isTownMissing = (m_criterion == 6 || m_criterion == NAV_LD_STREET) && !m_townLocation.containsId(NAV_LD_TOWN);
}

void CGSNavLI::responseDetails()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    CNavLocation details(m_proxy->getLI_LocationDetails(state));
    if (state == NAV_STATE_VALID) {
        trace.info(detailsFormat, details.toString().c_str());
        m_townLocation = details;
        callHandler();
    }
}

void CGSNavLI::responseLocationTexts()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    CNavStringList infos(m_proxy->getLI_LocationTexts(state));
    int count = 0;
    if (state == NAV_STATE_VALID) {
        if (infos.count() > 0) {
            trace.info(infoFormat, infos.at(0).c_str());
            sscanf(infos.at(0).c_str(), countFormat, &count);
        }
        m_townLocation.removeAt(m_townLocation.size() - 1);
        m_result.set(m_name, m_matchResult, count, &m_townLocation);
    }
}

void CGSNavLI::responseTransformation()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    CGSNavDescription transformation(m_proxy->getLI_LocationDetails(state));
    if (state == NAV_STATE_VALID) {
        trace.info(transformationFormat, transformation.toString().c_str());
        CGSNavCountryLocation country(transformation);
        CGSNavStateLocation region(m_townLocation);
        CGSNavDetailLocation detail(m_townLocation);
        m_townLocation = region;
        m_townLocation += country;
        m_townLocation += detail;
        callHandler();
    }
}

void CGSNavLI::responseSpeakableContent()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    m_name = m_proxy->getLI_SpeakableContent(state);
    if (state == NAV_STATE_VALID) {
        trace.info(receiveFileFormat, m_name.c_str());
        CHBString request(infoRequest);
        CHBString filter(emptyText);
        m_proxy->requestLocationTexts(m_events.listener(0x8000000e), m_townLocation, request, filter);
    }
}

void CGSNavLI::responseInputMode()
{
    if (!m_proxy)
        return;
    int state;
    m_mode = m_proxy->getLI_InputMode(state);
    if (state == NAV_STATE_VALID) {
        if (!m_townLocation.containsId(1)) {
            m_events.disconnect(0x80000003);
            m_events.connect(0x80000003, inputModeCallback);
            m_proxy->requestLI_GetDetails(m_events.listener(0x80000003), m_townLocation);
        } else {
            callHandler();
        }
    }
}
