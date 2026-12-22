/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/lmgr -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN15CTVNormAreaListC1Ev=0x08099b5c _ZN15CTVNormAreaListD1Ev=0x080728e0 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN10CTVEwsListC1Ev=0x089b42f0 _ZN10CTVEwsListD1Ev=0x089b4310 _ZN11CTVEwsEntryC1Ev=0x0907d53c _ZN11CTVEwsEntryD1Ev=0x0907d524 */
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
    int ewsState() const { return m_ewsState; }
    CTVEwsDataVector &ewsData() { return m_ewsData; }

private:
    char m_0[224];
    CMostPayload m_normAreas;
    char m_f8[220];
    CTVEwsDataVector m_ewsData;
    int m_normAreaState;
    char m_238[36];
    int m_ewsState;
};

extern const CHBTraceInfo processNormAreasTrace __asm__("d_09d08670");
extern const CHBTraceInfo processEwsDataTrace __asm__("d_09d0858c");
extern const char s_validEwsList[] __asm__("s_09716d74");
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

void CTVTunerPresCtrl::processEwsData()
{
    CHBTrace trace(&processEwsDataTrace);
    CTVEwsDataVector &data = m_tvTuner->ewsData();
    if (m_tvTuner->ewsState() == 2) {
        trace.info(s_validEwsList);
        CTVEwsList list;
        CTVEwsEntry entry;
        int count = data.count();
        for (int i = 0; i < count; i++) {
            entry.m_id = data.at(i).m_id;
            entry.setTime(convertEwsTime(data.at(i).m_time));
            entry.m_severity = convertSeverity(data.at(i).m_severity);
            entry.m_category = convertCategory(data.at(i).m_category);
            entry.m_text = data.at(i).m_text;
            list.add(entry);
            traceEwsEntry(entry);
        }
        sendEwsList(list);
    }
}
