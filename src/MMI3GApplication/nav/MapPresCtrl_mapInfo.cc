/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CMapInfoListC1ERKS_=0x08166864 _ZN12CMapInfoListD1Ev=0x08112394 _ZN10SGPositionC1Ev=0x08340410 _ZN10SGPositionD1Ev=0x0834043a _ZN11MapPositionC1Ev=0x08560280 _ZN8InfoListC1Ev=0x08562b14 _ZN8InfoListD1Ev=0x08562ab4 _ZN9InfoEntryD1Ev=0x0855e2d8 _ZN19CConfiguredFlagListC1ERKS_=0x080bbb08 _ZN19CConfiguredFlagListD1Ev=0x0804d504 */
#include "MapPresCtrl.h"

InfoEntry convertInfo(const CMapInfo &info) __asm__("FUN_0855e384");

extern const CHBTraceInfo traceMapInfo __asm__("d_09ce071c");
extern const char sResponseGetNumberOfPOIs[] __asm__("s_0955f6f8");
extern const char sUpdatingPosition[] __asm__("s_0955f724");
extern const char sNoPositionUpdate[] __asm__("s_0955f75c");
extern const char sRemoveDestinationFlag[] __asm__("s_0955f798");
extern const char sRemoveArea[] __asm__("s_0955f7c8");
extern const char sReplaceLocation[] __asm__("s_0955f7ec");
extern const char sTargetPoi[] __asm__("s_0955f828");
extern const char sLocation[] __asm__("s_0955f860");
extern const char sResponseGetInfoForPosition[] __asm__("s_0955f878");
extern const char sConfigureFailed[] __asm__("s_0955f8a4");
extern const char sConfigureGetFailed[] __asm__("s_0955f8e8");
extern const char sResponseConfigurePersonalDestinations[] __asm__("s_0955f930");
extern const char sEventUnhandled[] __asm__("s_0955f968");

enum {
    ResponseMapInfo = 0x80000000,
    ResponseConfigureFlags = 0x80000001
};

enum {
    EventResultOk = 0x200,
    EventResultDataOk = 0x202
};

inline int isAreaHidden(unsigned long long id)
{
    return (id < 16 || id > 21) && id != 9;
}

inline int isTextEmpty(const CHBString &text)
{
    return text.length() == 0;
}

void MapPresCtrl::processEvent_MapPresCtrlHelper(const CNavEvent &event)
{
    CHBTrace trace(&traceMapInfo);
    int result = event.m_status;
    switch (event.m_id) {
    case ResponseMapInfo: {
        CMapInfoList list(m_infoService->m_infos);
        int kind = m_infoService->m_infoKind;
        if (kind == 0) {
            int count = 0;
            for (int i = 0; i < list.count(); i++) {
                if (list[i].m_type == 1 || list[i].m_type == 6)
                    count++;
            }
            if (trace.isEnabled(64))
                trace.debug(sResponseGetNumberOfPOIs, count);
            updateNumberOfPOIs(count);
        } else if (kind == 1) {
            if (list.count() > 0 && m_mode == 3 && list[0].m_type == 0) {
                SGPosition target;
                if (list[0].m_location.getPosition(target)) {
                    const MapPosition &current = position();
                    if (target.latitude() != current.m_latitude || target.longitude() != current.m_longitude) {
                        if (trace.isEnabled(64))
                            trace.debug(sUpdatingPosition, target.toString().c_str());
                        MapPosition mapPosition;
                        mapPosition.m_latitude = target.latitude();
                        mapPosition.m_longitude = target.longitude();
                        updatePosition(mapPosition);
                    }
                } else {
                    trace.info(sNoPositionUpdate);
                }
            }
            InfoList infos;
            for (int i = 0; i < list.count(); i++) {
                InfoEntry info = convertInfo(list[i]);
                int isShown = 1;
                if (info.m_type == 5 && list[i].m_subType == 4) {
                    trace.info(sRemoveDestinationFlag, i);
                    isShown = 0;
                }
                if (info.m_type == 7) {
                    unsigned long long id = info.m_id;
                    if (isAreaHidden(id) && id != 10) {
                        trace.info(sRemoveArea, i);
                        isShown = 0;
                    }
                }
                if (info.m_type == 1 && isTextEmpty(list[i].m_location.getDisplayText())) {
                    const CTargetPois &pois = m_locations.targetPois();
                    for (int j = 0; j < pois.m_keys.count(); j++) {
                        unsigned long long id = (unsigned long long)pois.m_keys[j].m_high << 32 | pois.m_keys[j].m_low;
                        if (list[i].m_id == id) {
                            trace.info(sReplaceLocation);
                            info.m_location = pois.m_descriptions[j];
                            if (trace.isEnabled(64))
                                trace.debug(sTargetPoi, info.m_id, info.m_type, info.m_text.c_str(), info.m_longitude,
                                            info.m_latitude);
                            if (trace.isEnabled(64))
                                trace.debug(sLocation, info.m_location.toString().c_str());
                            break;
                        }
                    }
                }
                if (isShown)
                    infos.append(info);
            }
            if (trace.isEnabled(64))
                trace.debug(sResponseGetInfoForPosition, toString(infos).c_str());
            updateInfoForPosition(infos);
        }
        break;
    }
    case ResponseConfigureFlags: {
        int isNotDataOk = result != EventResultDataOk;
        int isNotOk = result != EventResultOk;
        if (isNotDataOk & isNotOk) {
            trace.error(sConfigureFailed);
            break;
        }
        CConfiguredFlagList flags(m_infoService->m_flags);
        int status;
        int flagsResult = m_infoService->getFlagsResult(status);
        if (status != 2)
            trace.error(sConfigureGetFailed);
        if (flagsResult == 0) {
            if (trace.isEnabled(64))
                trace.debug(sResponseConfigurePersonalDestinations, flags.toString().c_str());
            updateConfiguredFlags(flags);
        }
        break;
    }
    default:
        trace.warning(sEventUnhandled);
    }
}
