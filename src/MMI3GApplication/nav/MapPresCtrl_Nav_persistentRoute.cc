/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10SGPositionC1ERKiS1_=0x080c0750 _ZN10SGPositionD1Ev=0x0834043a _ZN16CDestinationFlagC1Ev=0x08d66ca8 _ZN13CTargetPoiKeyC1Ev=0x0816ab80 */
#include "MapPresCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int convertCoordinate(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");
int parseNumber(const char *text, char **end, int base) __asm__("FUN_08049dfc");
unsigned parseUnsigned(const char *text, char **end, int base) __asm__("FUN_0804a400");

extern const CHBTraceInfo tracePersistentRoute __asm__("d_09ce0798");
extern const char sFile[] __asm__("s_09561c04");
extern const char sReceivedUpdate[] __asm__("s_09561f18");
extern const char sDestination[] __asm__("s_09561f5c");
extern const char sFlagLocation[] __asm__("s_09561f84");
extern const char sElement[] __asm__("s_09561fc4");
extern const char sIndexType[] __asm__("s_09561fe8");
extern const char sGeographicalPosition[] __asm__("s_0956200c");
extern const char sPoiCategory[] __asm__("s_09562048");
extern const char sPoiIndexSubType[] __asm__("s_09562078");
extern const char sIconId[] __asm__("s_095620ac");
extern const char sSeparator[] __asm__("d_095620d8");
extern const char sTargetPois[] __asm__("s_095620dc");

enum {
    ElementGeographicalPosition = 124,
    ElementIconId = 282,
    ElementPoiId = 283,
    ElementPoiCategory = 520,
    ElementIndexType = 4096,
    ElementPoiIndexSubType = 16643
};

enum { FlagDestination = 4 };

void MapPresCtrl_Nav::updatePersistentRoute()
{
    CHBTrace trace(&tracePersistentRoute);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sReceivedUpdate, m_persistentRoute.m_current, m_persistentRoute.toString().c_str());
        for (int i = 0; i < m_persistentRoute.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sDestination, i, m_persistentRoute[i].toString().c_str());
        }
    }
    if ((unsigned)m_persistentRoute.m_current > 19)
        hbAssertFailed(295, sFile);
    CDestinationFlag flag;
    CTargetPoiKey poi;
    int hadTargetPois = m_targetPois.m_keys.count() > 0;
    int isTargetPoi = 0;
    poi.m_24 = 0;
    m_targetPois.m_keys.clear();
    m_targetPois.m_descriptions.clear();
    m_flags.clear();
    for (int i = 0; i < m_persistentRoute.count(); i++) {
        const CLocationElementDescriptions &guidable = m_persistentRoute[i].m_guidable;
        for (int j = 0; j < guidable.count(); j++) {
            if (trace.isEnabled(64)) {
                const int &longitude = guidable[j].m_longitude;
                const int &latitude = guidable[j].m_latitude;
                trace.debug(sFlagLocation, i, j, longitude, latitude, guidable[j].toString().c_str());
            }
            if (guidable[j].m_longitude != 0 && guidable[j].m_latitude != 0) {
                if (j + 1 == guidable.count()) {
                    flag.m_type = FlagDestination;
                    flag.m_index = 0;
                } else {
                    flag.m_type = FlagDestination;
                    flag.m_index = j;
                }
                const int &x = guidable[j].m_longitude;
                const int &y = guidable[j].m_latitude;
                flag.m_position = SGPosition(x, y);
                m_flags.append(flag);
            }
        }
        if (i >= m_persistentRoute.m_current) {
            CLocationElementDescriptions &detail = m_persistentRoute[i].m_detail;
            isTargetPoi = 0;
            for (int j = 0; j < detail.count(); j++) {
                if (trace.isEnabled(64)) {
                    const CLocationElementDescription &criterion = detail[j];
                    const CLocationElementDescription &latitude = detail[j];
                    const CLocationElementDescription &longitude = detail[j];
                    const CLocationElementDescription &text = detail[j];
                    trace.debug(sElement, criterion.m_criterion, latitude.m_latitude, longitude.m_longitude, text.m_text.c_str());
                }
                switch (detail[j].m_criterion) {
                case ElementIndexType:
                    if (trace.isEnabled(64))
                        trace.debug(sIndexType, j, detail[j].m_text.c_str());
                    isTargetPoi = 1;
                    break;
                case ElementGeographicalPosition: {
                    if (trace.isEnabled(64))
                        trace.debug(sGeographicalPosition, detail[j].m_text.c_str());
                    int longitude = 0;
                    int latitude = 0;
                    const CLocationElementDescription &x = detail[j];
                    const CLocationElementDescription &y = detail[j];
                    convertCoordinate(5, x.m_longitude, y.m_latitude, 3, &longitude, &latitude);
                    poi.m_longitude = longitude;
                    poi.m_latitude = latitude;
                    break;
                }
                case ElementPoiCategory:
                    if (trace.isEnabled(64))
                        trace.debug(sPoiCategory, detail[j].m_text.c_str());
                    poi.m_category = parseUnsigned(detail[j].m_text.c_str(), 0, 10);
                    break;
                case ElementPoiIndexSubType:
                    if (trace.isEnabled(64))
                        trace.debug(sPoiIndexSubType, detail[j].m_text.c_str());
                    poi.m_iconId = parseNumber(detail[j].m_text.c_str(), 0, 10);
                    break;
                case ElementIconId:
                    if (trace.isEnabled(64))
                        trace.debug(sIconId, detail[j].m_text.c_str());
                    poi.m_iconId = parseNumber(detail[j].m_text.c_str(), 0, 10);
                    break;
                case ElementPoiId: {
                    const CHBString &text = detail[j].m_text;
                    CHBString id(text);
                    poi.m_high = parseUnsigned(id.c_str(), 0, 10);
                    CHBStringIterator separator = id.find(CHBString(sSeparator));
                    ++separator;
                    poi.m_low = parseUnsigned(id.mid(separator).c_str(), 0, 10);
                    break;
                }
                }
            }
            if (isTargetPoi == 1) {
                m_targetPois.m_keys.append(poi);
                m_targetPois.m_descriptions.append(m_persistentRoute[i]);
            }
        }
    }
    notify(2);
    if (m_targetPois.m_keys.count() > 0 || hadTargetPois)
        notify(4);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sTargetPois, m_targetPois.m_keys.count());
    }
}
