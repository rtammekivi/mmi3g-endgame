/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 */
#include "CNavRISegmentInfoList.h"

extern const CHBTraceInfo locationListTrace __asm__("d_09d10fdc");
extern const char locationListText[] __asm__("s_098691e0");

class CNavLocationDescriptionStream {
public:
    virtual ~CNavLocationDescriptionStream();
    virtual int write(CNavDataBuffer &buffer);
    void clear() __asm__("FUN_08e3a2d4");
};

inline const CNavLocationDescription *CNavRISegmentInfoList::locationAt(int index) const
{
    const CNavRISegmentInfo *info = infoAt(index);
    return info ? info->location() : 0;
}

int CNavRISegmentInfoList::getLocationList(int type, CNavLocationDescriptionStream &locations) const
{
    int ok = 1;
    CHBTrace trace(&locationListTrace);
    locations.clear();
    int amount = count(type);
    CNavDataBuffer buffer(amount * 256 + 256);
    buffer.writeCount(amount);
    if (amount > 0) {
        int size = m_infos.count();
        ok = 0;
        int found = 0;
        int isDone = 0;
        for (int i = 0; i < size && !*&isDone; i++) {
            const CNavRISegmentInfo *info = infoAt(i);
            if (info && type == info->type()) {
                const CNavLocationDescription *location = locationAt(i);
                if (__builtin_expect(location != 0, 0)) {
                    ok = location->write(buffer);
                    if (ok) {
                        found++;
                        if (amount == found)
                            isDone = 1;
                    } else {
                        isDone = 1;
                    }
                }
            }
        }
        if (amount == found)
            ok = locations.write(buffer);
        if (!ok)
            trace.warning(locationListText, type, amount, found);
    }
    return ok;
}
