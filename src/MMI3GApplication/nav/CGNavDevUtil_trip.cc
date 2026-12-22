/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavTripItemC1Ev=0x08e394b8 _ZN12CNavTripItemD1Ev=0x08e393e8 _ZN16CNavTripItemDataC1ERKS_=0x08e3ef74 _ZN16CNavTripItemDataC1Ev=0x08e3ecec _ZN16CNavTripItemDataD1Ev=0x08e3ed6c _ZN17CNavTripSegmentIdC1ERK9CHBString=0x081b0558 _ZN17CNavTripSegmentIdC1Ev=0x081b030c _ZN17CNavTripSegmentIdD1Ev=0x081b0388 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevRequests.h"

extern const char s_convertSegId[] __asm__("s_098475cc");
extern const char s_segIdContainerInLdDetectedSize[] __asm__("s_098475e0");
extern const CHBTraceInfo traceBaseCGNavDevUtilConvertSegId __asm__("d_09d0f764");

class CNavTripSegmentId {
public:
    CNavTripSegmentId();
    explicit CNavTripSegmentId(const CHBString &text);
    ~CNavTripSegmentId();
    int load(const char *data) __asm__("FUN_081b0544");
    int store(char *data) const __asm__("FUN_081b05d4");
    CHBString &toString(CHBString &text) const __asm__("FUN_081b060c");

private:
    int m_0[5];
};



const CNavTripStart &navTripStart(CNavTripStart &start, const CNavLocation &location)
{
    CHBTrace trace(&traceBaseCGNavDevUtilConvertSegId);
    CNavTripItem item;
    start.clear();
    for (int i = 0; i < location.size(); i++) {
        const CNavLocationEntry &entry = location.at(i);
        if (entry.getFormat() == 18) {
            CNavGeoPos position = entry.getPosition();
            item.set(entry.getCriterion(), entry.getFormat(), position.getLongitude(), position.getLatitude());
            start.append(item);
        } else {
            int criterion = entry.getCriterion();
            if (criterion == 281) {
                CHBString text = entry.getValue();
                CNavTripSegmentId segmentId(text);
                CNavTripItemData data;
                segmentId.store(data.data(16));
                CHBString value;
                value = segmentId.toString(value);
                if (trace.isEnabled(64))
                    trace.debug(s_convertSegId, value.c_str());
                item.set(criterion, data);
                start.append(item);
            } else if (entry.getCriterion() == 263 && entry.getValue().length() != 0) {
                int next = i + 1;
                if (next < location.size() && location.at(next).getCriterion() == 518 && location.at(next).getValue().length() == 0) {
                    item.set(entry.getCriterion(), entry.getValue());
                    start.append(item);
                }
            } else if (entry.getCriterion() < 768 || entry.getCriterion() > 777) {
                item.set(entry.getCriterion(), entry.getValue());
                start.append(item);
            }
        }
    }
    return start;
}

const CNavLocation &navLocation(CNavLocation &location, const CNavTripStart &source)
{
    CHBTrace trace(&traceBaseCGNavDevUtilConvertSegId);
    CHBString text;
    location.clear();
    CNavTripItem item;
    for (int i = 0; i < source.count(); i++) {
        item = source.at(i);
        if (item.format() == 18) {
            CNavGeoPos position;
            int longitude;
            int latitude;
            item.getPosition(longitude, latitude);
            position.setLongitude(longitude);
            position.setLatitude(latitude);
            location.set(item.criterion(), position);
        } else if (item.criterion() == 281) {
            CNavTripItemData data(item.data());
            if (trace.isEnabled(64))
                trace.debug(s_segIdContainerInLdDetectedSize, data.size());
            CNavTripSegmentId segmentId;
            segmentId.load(data.data(2048));
            CHBString value;
            value = segmentId.toString(value);
            location.set(item.criterion(), value);
        } else if (item.format() == 1) {
            item.getText(text);
            location.set(item.criterion(), text);
        }
    }
    return location;
}
