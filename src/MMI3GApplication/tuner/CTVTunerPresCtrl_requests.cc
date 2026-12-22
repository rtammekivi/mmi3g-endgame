/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/lmgr -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN15CTVNormAreaListC1Ev=0x08099b5c _ZN15CTVNormAreaListD1Ev=0x080728e0 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CTVTunerPresCtrl.h"
#include "CMostProperty.h"

CMostStream &operator<<(CMostStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");
int readByte(CMostPayloadBase &stream, unsigned char &value) __asm__("FUN_0805e960");
void selectNextService(CTVTunerDevCtrl *ctrl, int up, const int &mode) __asm__("FUN_0847809c");
void setNormAreas(CTVTunerDevCtrl *ctrl, const CMostPayload &areas) __asm__("FUN_084781a4");

class CTVTunerDevCtrl {
public:
    int normAreaState() const { return m_normAreaState; }
    const CMostPayload &normAreas() const { return m_normAreas; }

private:
    char m_0[224];
    CMostPayload m_normAreas;
    char m_f8[316];
    int m_normAreaState;
};

extern const CHBTraceInfo processNormAreasTrace __asm__("d_09d08670");
extern const char s_newNormList[] __asm__("s_09716be8");
extern const char s_newNormArea[] __asm__("s_09716c0c");
extern const char s_emptyNormList[] __asm__("s_09716c20");
extern const CHBTraceInfo selectNextServiceTrace __asm__("d_09d08844");
extern const CHBTraceInfo setNormAreasTrace __asm__("d_09d087e4");
extern const char s_selectNextService[] __asm__("s_097181b0");
extern const char s_selectFailed[] __asm__("s_097181e4");
extern const char s_normArea[] __asm__("s_09718bd8");
extern const char s_noNormAreas[] __asm__("s_09718bec");

void CTVTunerPresCtrl::selectNextService(const int &direction, const int &mode)
{
    CHBTrace trace(&selectNextServiceTrace);
    trace.info(s_selectNextService, direction, mode);
    int serviceMode;
    int up = 1;
    bool valid = true;
    switch (mode) {
    case 1:
        serviceMode = 1;
        break;
    case 2:
        serviceMode = 2;
        break;
    default:
        valid = false;
        break;
    }
    switch (direction) {
    case 1:
        up = 1;
        break;
    case 2:
        up = 0;
        break;
    default:
        valid = false;
        break;
    }
    if (valid && state() == 3) {
        ::selectNextService(m_tvTuner, up, serviceMode);
    } else {
        trace.info(s_selectFailed);
        responseSelectNextService(0);
    }
}

void CTVTunerPresCtrl::setNormAreas(const CTVNormAreaList &areas)
{
    CHBTrace trace(&setNormAreasTrace);
    CMostPayload payload;
    int count = areas.count();
    for (int i = 0; i < count; i++) {
        if (trace.isEnabled(64))
            trace.debug(s_normArea, i, areas.at(i));
        payload << (unsigned char)areas.at(i);
    }
    if (payload.size())
        ::setNormAreas(m_tvTuner, payload);
    else
        trace.info(s_noNormAreas);
}

void CTVTunerPresCtrl::processNormAreas()
{
    CHBTrace trace(&processNormAreasTrace);
    int state = m_tvTuner->normAreaState();
    CMostPayload payload(m_tvTuner->normAreas());
    CTVNormAreaList areas;
    if (state == 2) {
        trace.info(s_newNormList);
        int count = payload.size();
        for (int i = 0; i < count; i++) {
            unsigned char area;
            readByte(payload, area);
            trace.info(s_newNormArea, i, area);
            areas.add(area);
        }
        if (areas.count() > 0)
            updateNormAreas(areas);
        else
            trace.info(s_emptyNormList);
    }
}
