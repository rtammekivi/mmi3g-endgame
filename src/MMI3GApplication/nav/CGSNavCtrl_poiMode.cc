/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN12CNavLocationD2Ev=0x080ff20c _ZN10CNavIdListC1ERKS_=0x0831b288 _ZN10CNavIdListD1Ev=0x080728e0 _ZN22CGSNavPoiCriterionListC1ERKS_=0x08db1b78 _ZN22CGSNavPoiCriterionListD1Ev=0x08598cf8 _ZN22CGSNavFilteredLocationC1ERK12CNavLocation=0x08dbc8c4 _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 */
#include "CGSNavCtrl.h"
#include "CGSNavLocationFilters.h"

class CGSNavFilteredLocation : public CNavLocation {
public:
    CGSNavFilteredLocation(const CNavLocation &location);
};

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9c4");
extern const char numberFormat[] __asm__("s_0985015c");
extern const char separator[] __asm__("s_0985051c");
extern const char fieldFormat[] __asm__("s_09850588");
extern const char lastFieldFormat[] __asm__("s_0985058c");
extern const char setModeFormat[] __asm__("s_09850594");
extern const char zeroText[] __asm__("s_098505b8");

void CGSNavCtrl::requestPOI_setMode(const SGSNavPoiMode &mode)
{
    CHBTrace trace(&traceInfo);
    CHBString text;
    CHBString field;
    for (int i = 0; i < mode.m_ids.count(); i++) {
        CHBString number;
        number.format(numberFormat, mode.m_ids.at(i));
        text.append(number);
        text.append(separator);
    }
    field.format(fieldFormat, mode.m_mode);
    text.append(field);
    field.format(fieldFormat, mode.m_radius);
    text.append(field);
    field.format(lastFieldFormat, mode.m_limit);
    text.append(field);
    for (int i = 0; i < mode.m_criteria.count(); i++) {
        CHBString number;
        number.format(numberFormat, mode.m_criteria.at(i));
        text.append(number);
        text.append(separator);
    }
    field.format(fieldFormat, mode.m_handle);
    text.append(field);
    trace.info(setModeFormat, text.c_str());
    m_poiStrategy.set((int)&m_poiStrategies[11], mode.m_ids);
    CHBString result(zeroText);
    switch (mode.m_mode) {
    case 0: {
        CGSNavFilteredLocation location(mode.m_location);
        m_isLocationSet.set(1);
        *m_location.location() = CGSNavDescription(location);
        m_isLocationSet.set(0);
        *m_location.location() = CGSNavDescription(location);
        break;
    }
    case 4: {
        CHBString handle;
        handle.format(numberFormat, mode.m_handle);
        sendSetPoiModeResult(2, handle);
        break;
    }
    case 5:
        sendSetPoiModeResult(0, result);
        break;
    case 2:
        m_locationMode.set(2, -1);
        break;
    case 3:
        m_locationMode.set(3, -1);
        break;
    case 1:
    default:
        sendSetPoiModeResult(1, result);
        break;
    }
    CHBString radius;
    radius.format(numberFormat, mode.m_radius);
    CHBString limit;
    limit.format(numberFormat, mode.m_limit);
    {
        CNavLocation location(mode.m_location);
        m_poiMode.set(mode.m_criteria, radius, limit, location);
    }
    m_startPoiSearch.notify();
}
