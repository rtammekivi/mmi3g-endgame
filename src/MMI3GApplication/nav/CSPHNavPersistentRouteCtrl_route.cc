/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN6CRouteC1Ev=0x0833eed4 _ZN6CRouteD1Ev=0x0833edd4 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationC1ERKS_=0x08343194 _ZN9CLocationD1Ev=0x080ff20c _ZN17CRouteDescriptionC1Ev=0x08569e24 _ZN17CRouteDescriptionD1Ev=0x08569dd8 */
#include "CSPHNavPersistentRouteCtrl.h"

extern const CHBTraceInfo traceLocations __asm__("d_09ce0bac");
extern const char sRequestRmMakeRoutePersistent[] __asm__("s_0956d458");
extern const char sRoutePoint[] __asm__("d_0956d4b0");

enum { LocationCountry = 1 };

void CSPHNavPersistentRouteCtrl::requestRmMakeRoutePersistent(const CRouteDescription &description)
{
    CRoute route;
    description.read(route);
    CHBTrace trace(&traceLocations);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sRequestRmMakeRoutePersistent, description.m_current);
        for (unsigned char i = 0; i < route.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sRoutePoint, route.at(i).toString().c_str());
        }
    }
    m_data->setRouteIndex(description.m_current);
    if (getIndexOfLocationWhichHasNoNavID(route, m_navIdIndex)) {
        m_data->setEveryNavIDAvailable(0);
        m_data->setLocationWithoutNavID(route.at(m_navIdIndex).location());
    } else {
        m_data->setEveryNavIDAvailable(1);
    }
    for (signed char i = 0; i < route.count(); i++) {
        CHBString country;
        if (route.at(i).location().country(country)) {
            CHBString translation;
            if (country.length() != 0 && findCountryTranslation(country, m_presenter->m_language.language(), translation) && country != translation) {
                CLocation location(route.at(i).location());
                CLocation detail(route.at(i).detail());
                CLocation guidable(route.at(i).guidable());
                location.setText(LocationCountry, translation);
                route.at(i).setLocation(location);
                route.at(i).setDetail(detail);
                route.at(i).setGuidable(guidable);
            }
        }
    }
    m_data->setRoute(route);
    if (getIndexOfLocationWhichHasNoCountryTranslated(route, m_translationIndex)) {
        m_data->setEveryCountryTranslated(0);
        CLocation location;
        CHBString country;
        route.at(m_translationIndex).location().country(country);
        location.setCountry(country);
        m_data->setLocationWithForeignCountry(location);
        m_data->rmMakeRoutePersistentCalledWithCountryInOtherLanguage();
    } else {
        m_data->setEveryCountryTranslated(1);
        if (getIndexOfLocationWhichHasNoNavID(route, m_navIdIndex))
            m_data->rmMakeRoutePersistentCalled();
        else
            m_data->rmMakeRoutePersistentCalledAllNavIDsAvailable();
    }
}
