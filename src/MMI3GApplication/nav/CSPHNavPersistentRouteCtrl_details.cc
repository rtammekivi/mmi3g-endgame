/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN6CRouteC1Ev=0x0833eed4 _ZN6CRouteD1Ev=0x0833edd4 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationC1ERKS_=0x08343194 _ZN9CLocationD1Ev=0x080ff20c _ZN17CRouteDescriptionC1Ev=0x08569e24 _ZN17CRouteDescriptionD1Ev=0x08569dd8 */
#include "CSPHNavPersistentRouteCtrl.h"

int completeLocation(CLocation &location, const CLocation &details) __asm__("FUN_085a1420");
int mergeLocationDetails(CLocation &location, const CLocation &details) __asm__("FUN_085a13b4");

extern const CHBTraceInfo traceCtrl __asm__("d_09ce0ba0");
extern const char sEmpty[] __asm__("d_0956d278");
extern const char sResultOk[] __asm__("s_0956cfcc");
extern const char sResultInvalid[] __asm__("s_0956cfd8");
extern const char sResultDataOk[] __asm__("s_0956cfe8");
extern const char sResultDataInvalid[] __asm__("s_0956cff8");
extern const char sResultRequestError[] __asm__("s_0956d00c");
extern const char sResultRequestBusy[] __asm__("s_0956d024");
extern const char sUnbekanntI[] __asm__("s_0956d038");
extern const char sProcessEventNavDevCtrl[] __asm__("s_0956d86c");
extern const char sDeviceResponseFailed[] __asm__("s_0956d8b8");
extern const char sErrorGetDetailsResult[] __asm__("s_0956d8f4");
extern const char sResponsePoiGetDetailsResult[] __asm__("s_0956d920");
extern const char sErrorNotACountry[] __asm__("s_0956d964");

enum { ResponseGetDetailsResult = 0x80000003 };

enum {
    LocationCountry = 1,
    LocationNavID = 121,
    LocationCountryAbbreviation = 263
};

void CSPHNavPersistentRouteCtrl::processEvent(const CNavDeviceEvent &event)
{
    CHBTrace trace(&traceCtrl);
    int result = event.m_result;
    CHBString name;
    switch (result) {
    case eResultOk:
        name = CHBString(sResultOk);
        break;
    case eResultInvalid:
        name = CHBString(sResultInvalid);
        break;
    case eResultDataOk:
        name = CHBString(sResultDataOk);
        break;
    case eResultDataInvalid:
        name = CHBString(sResultDataInvalid);
        break;
    case eResultRequestError:
        name = CHBString(sResultRequestError);
        break;
    case eResultRequestBusy:
        name = CHBString(sResultRequestBusy);
        break;
    default:
        name.format(sUnbekanntI, result);
    }
    if (trace.isEnabled(64))
        trace.debug(sProcessEventNavDevCtrl, name.c_str(), event.m_id);
    int isNotDataOk = result != eResultDataOk;
    int isNotOk = result != eResultOk;
    if (isNotDataOk & isNotOk) {
        if (trace.isEnabled(2))
            trace.critical(sDeviceResponseFailed);
        return;
    }
    switch (event.m_id) {
    case ResponseGetDetailsResult: {
        int status = m_deviceCtrl->m_detailsStatus;
        const CLocation &details = m_deviceCtrl->m_details;
        if (!isStatusValid(status)) {
            if (trace.isEnabled(2))
                trace.critical(sErrorGetDetailsResult);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sResponsePoiGetDetailsResult, details.toString().c_str());
        if (m_data->m_isEveryCountryTranslated == 0) {
            CHBString oldCountry;
            CHBString newCountry;
            CLocation location(m_data->m_route.location(m_translationIndex).location());
            location.country(oldCountry);
            if (details.country(newCountry)) {
                CHBString abbreviation(sEmpty);
                details.countryAbbreviation(abbreviation);
                location.setText(LocationCountry, newCountry);
                addCountryTranslation(abbreviation, oldCountry, m_presenter->m_language.language(), newCountry);
                CRoute route;
                route = m_data->m_route;
                CLocation translated(route.at(m_translationIndex).location());
                CLocation detail(route.at(m_translationIndex).detail());
                CLocation guidable(route.at(m_translationIndex).guidable());
                translated.setText(LocationCountry, newCountry);
                route.at(m_translationIndex).setLocation(translated);
                route.at(m_translationIndex).setDetail(detail);
                route.at(m_translationIndex).setGuidable(guidable);
                m_data->setRoute(route);
            }
            signed char index = 0;
            if (getNextIndexOfLocationWhichHasNoCountryTranslated(m_data->m_route, index, m_translationIndex + 1)) {
                m_translationIndex = index;
                CLocation nextLocation;
                CHBString country;
                m_data->m_route.location(m_translationIndex).location().country(country);
                nextLocation.setCountry(country);
                m_data->setLocationWithForeignCountry(nextLocation);
                m_data->setEveryCountryTranslated(0);
            } else {
                m_data->setEveryCountryTranslated(1);
            }
            m_data->liGetDetailsResultReceived();
            m_data->leaveDummy();
        } else if (m_data->m_isEveryNavIDAvailable == 0) {
            CLocation location(m_data->m_route.location(m_navIdIndex).location());
            if (details.has(LocationNavID) || (location.count() == 1 && location.has(LocationCountry)) ||
                (location.count() == 2 && location.has(LocationCountry) && location.has(LocationCountryAbbreviation))) {
                if (details.has(LocationNavID)) {
                    CRoute route;
                    route = m_data->m_route;
                    CLocation completed(route.at(m_navIdIndex).location());
                    CLocation detail(route.at(m_navIdIndex).detail());
                    CLocation guidable(route.at(m_navIdIndex).guidable());
                    completeLocation(completed, details);
                    completeLocation(guidable, details);
                    mergeLocationDetails(guidable, details);
                    route.at(m_navIdIndex).setLocation(completed);
                    route.at(m_navIdIndex).setDetail(detail);
                    route.at(m_navIdIndex).setGuidable(guidable);
                    m_data->setRoute(route);
                }
                signed char index = 0;
                if (getNextIndexOfLocationWhichHasNoNavID(m_data->m_route, index, m_navIdIndex + 1)) {
                    m_navIdIndex = index;
                    m_data->setLocationWithoutNavID(m_data->m_route.location(m_navIdIndex).location());
                    m_data->setEveryNavIDAvailable(0);
                } else {
                    m_data->setEveryNavIDAvailable(1);
                }
                m_data->liGetDetailsResultReceived();
                m_data->leaveDummy();
            } else {
                if (trace.isEnabled(2))
                    trace.critical(sErrorNotACountry);
                m_data->noNavIDReceived();
            }
        } else {
            m_data->liGetDetailsResultReceived();
        }
        break;
    }
    }
}
