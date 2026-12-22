/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"

extern const char s_empty[] __asm__("s_093f2d1c");
extern const char s_isTransformHasEmptyHousenumber[] __asm__("s_093f2d20");
extern const char s_copyingGeoCoordinateIdIntoTheGuidableLD[] __asm__("s_093f2d48");
extern const char s_copyingNavIdIntoTheGuidableLD[] __asm__("s_093f2d78");
extern const CHBTraceInfo traceBaseCGNavAppUtil __asm__("d_09a6dabc");

void removeReachedPoints(CNavRoute &route)
{
    for (int i = 0; i < route.size(); i++) {
        CNavRouteOption option(route.getPoint(i).m_option);
        option.setFast(0);
        option.setShort(0);
        option.setEconomic(0);
        option.setDynamic(0);
        route.getPoint(i).m_option = option;
    }
}

CNavRoute trimRoute(const CNavRoute &route)
{
    CNavRoute result(route);
    for (int i = 0; i < result.size(); i++) {
        CNavLocation description(result.getPoint(i).m_details.getDescription());
        CNavLocation location(result.getPoint(i).m_details.getLocation());
        CNavLocation guidable(result.getPoint(i).m_details.getDetails());
        if (location.isEmpty()) {
            CNavLocationEntry entry;
            if (guidable.isEmpty() && description.get(NAV_LD_NAV_ID, entry)) {
                entry.setCriterion(NAV_LD_NAV_ID);
                guidable.set(entry);
            }
        }
        CNavLocationDetails details(description, location, guidable, s_empty);
        details.setTitle(result.getPoint(i).m_details.getTitle());
        result.getPoint(i).m_details = details;
    }
    return result;
}

CNavLocationDetails mergeLocations(const CNavLocation &description, const CNavLocation &location, const CNavLocation &details, int isTransform)
{
    CHBTrace trace(&traceBaseCGNavAppUtil);
    if (description.isEmpty())
        return CNavLocationDetails();
    if (details.size() == 0) {
        CNavLocation guidable;
        bool hasEmptyHouseNumber = false;
        if (isTransform) {
            CHBString houseNumber;
            if (description.getHouseNumber(houseNumber))
                hasEmptyHouseNumber = houseNumber.isEmpty();
        }
        if (trace.isEnabled(64))
            trace.debug(s_isTransformHasEmptyHousenumber, isTransform, hasEmptyHouseNumber);
        if (isTransform && !hasEmptyHouseNumber) {
            CNavLocationEntry entry;
            if (description.get(NAV_LD_GEO_POS, entry)) {
                if (trace.isEnabled(64))
                    trace.debug(s_copyingGeoCoordinateIdIntoTheGuidableLD);
                guidable.set(entry);
            }
        } else {
            {
                CNavLocationEntry entry;
                if (location.get(NAV_LD_GEO_POS, entry)) {
                    if (trace.isEnabled(64))
                        trace.debug(s_copyingGeoCoordinateIdIntoTheGuidableLD);
                    guidable.set(entry);
                }
            }
            {
                CNavLocationEntry entry;
                if (location.get(NAV_LD_NAV_ID, entry)) {
                    if (trace.isEnabled(64))
                        trace.debug(s_copyingNavIdIntoTheGuidableLD);
                    guidable.set(entry);
                }
            }
        }
        return CNavLocationDetails(description, location, guidable, s_empty);
    }
    return CNavLocationDetails(description, location, details, s_empty);
}
