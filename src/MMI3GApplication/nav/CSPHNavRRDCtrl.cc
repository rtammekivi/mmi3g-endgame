/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: sscanf=0x0804b4d8 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN11CNavRrdInfoC1ERKS_=0x08339eb2 _ZN15CNavPoiPositionC1Ev=0x08574b88 _ZN15CNavPoiPositionD1Ev=0x08574ba4 _ZN19CNavPoiPositionListC1Ev=0x08574c50 _ZN19CNavPoiPositionListD1Ev=0x08574bf8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN7CHBListIlEC1Ev=0x08099b5c _ZTV14CSPHNavRRDCtrl=0x09573c10 _ZN14CSPHNavRRDCtrlC1EP15CSPHNavPresCtrl=0x08593064 */
#include "CSPHNavRRDCtrl.h"

extern "C" int sscanf(const char *text, const char *format, ...);

extern const CHBTraceInfo traceRRDListener __asm__("d_09ce1250");
extern const CHBTraceInfo traceRRDCtrl __asm__("d_09ce125c");
extern const char sStartQueuedRequest[] __asm__("s_09573d3c");
extern const char sEmpty[] __asm__("s_09573d60");
extern const char sBusy[] __asm__("s_09573d64");
extern const char sStart[] __asm__("s_09573d94");
extern const char sCalculatedInfo[] __asm__("s_09573e3c");
extern const char sCalculatedInfoError[] __asm__("s_09573e74");
extern const char sRequestForPosition[] __asm__("s_09573eb8");
extern const char sPositionString[] __asm__("s_09573ef4");
extern const char sPositionEmpty[] __asm__("s_09573f14");
extern const char sTwoLongs[] __asm__("s_09573f38");
extern const char sPosition[] __asm__("s_09573f40");
extern const char sPositionZero[] __asm__("s_09573f70");
extern const char sNotStarted[] __asm__("s_09573f8c");
extern const char sRequestRrdStartCalculation[] __asm__("s_09573dec");
extern const char sValueListInvalid[] __asm__("s_09573c34");
extern const char sValueListCountInvalid[] __asm__("s_09573c78");
extern const char sIdSeparator[] __asm__("s_09573cc0");
extern const char sId[] __asm__("s_09573cc4");
extern const char sAnchorFound[] __asm__("s_09573cc8");
extern const char sAnchorNotFound[] __asm__("s_09573d00");

static inline const CNavValueList &valueList(const CSGNavLiPoiProxy *proxy, int &state)
{
    state = proxy->poiStates().valueList();
    return proxy->poiValueList();
}

static inline unsigned valueListCount(const CSGNavLiPoiProxy *proxy, int &state)
{
    state = proxy->poiStates().valueListCount();
    return proxy->poiValueListCount();
}

bool CSPHNavRRDCtrl::isAnchorInThePOIList(const CHBString &anchor, int &index)
{
    int state;
    m_poiList = valueList(m_ctrl->liPoiProxy(), state);
    if (state != 2) {
        CHBTrace trace(&traceRRDCtrl);
        if (trace.isEnabled(64))
            trace.debug(sValueListInvalid);
        return false;
    }
    m_poiCount = valueListCount(m_ctrl->liPoiProxy(), state);
    if (state != 2) {
        CHBTrace trace(&traceRRDCtrl);
        if (trace.isEnabled(64))
            trace.debug(sValueListCountInvalid);
        return false;
    }
    for (unsigned i = 0; i < m_poiCount; i++) {
        CHBString name(m_poiList[i].m_name);
        if (m_poiList[i].m_hasId) {
            name.append(sIdSeparator);
            CHBString id;
            id.format(sId, m_poiList[i].m_id);
            name.append(id);
        }
        if (name == anchor) {
            if (m_poiCount - i >= m_numberToCalc) {
                index = i;
                CHBTrace trace(&traceRRDCtrl);
                if (trace.isEnabled(64))
                    trace.debug(sAnchorFound);
                return true;
            } else {
                CHBTrace trace(&traceRRDCtrl);
                if (trace.isEnabled(64))
                    trace.debug(sAnchorNotFound);
                return false;
            }
        }
    }
    CHBTrace trace(&traceRRDCtrl);
    if (trace.isEnabled(64))
        trace.debug(sAnchorNotFound);
    return false;
}

void CSPHNavRRDCtrl::startQueuedRequest(int state)
{
    if (state == 0 && m_queuedNumber) {
        CHBTrace trace(&traceRRDCtrl);
        if (trace.isEnabled(64))
            trace.debug(sStartQueuedRequest);
        m_ctrl->m_navAppProxy->requestRRD_StartCalculation(m_queuedRoute);
        m_numberToCalc = m_queuedNumber;
        m_distances.resize(0, 0);
        m_received = 0;
        m_queuedNumber = 0;
    }
}

void CSPHNavRRDCtrl::requestRrdStartCalculation(const CHBString &anchor, const int &numberToCalc)
{
    CHBTrace trace(&traceRRDCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestRrdStartCalculation, anchor.c_str(), numberToCalc);
    if (isRrdSupported()) {
        m_numberToCalc = numberToCalc;
        int index = 0;
        bool found = isAnchorInThePOIList(anchor, index);
        if (found) {
            startCalculationFrom(index);
        } else {
            m_anchor = anchor;
            m_ctrl->updateRrdAnchor(anchor, 0);
            m_anchorPending = 1;
        }
    }
}

CSPHNavRRDCtrl::CSPHNavRRDCtrl(CSPHNavPresCtrl *ctrl)
    : m_ctrl(ctrl), m_received(0), m_numberToCalc(0), m_poiCount(0), m_anchorPending(0), m_anchor(sEmpty)
{
    m_distances.resize(0, 0);
}

inline CNavLocationDetails detailsOf(const CNavLocation &location, const CHBString &description)
{
    return CNavLocationDetails(location, description);
}

void CSPHNavRRDCtrl::startCalculation(const CNavValueList &list, int first, unsigned count)
{
    CNavRoute route;
    CHBTrace trace(&traceRRDCtrl);
    for (unsigned i = 0; i < count; i++) {
        CNavLocation location;
        SNavLDElement elements[2];
        elements[0].clear();
        elements[0].m_criterion = NAV_LD_GEO_POS;
        elements[1].clear();
        elements[1].m_criterion = -1;
        elements[0].m_longitude = list[first + i].m_position.getLongitude();
        elements[0].m_latitude = list[first + i].m_position.getLatitude();
        CNavRoutePoint point;
        point.m_details = detailsOf(CNavLocation(elements), CHBString(sEmpty));
        route.appendPoint(point);
    }
    if (m_ctrl->m_navAppProxy->m_rrdBusy) {
        if (trace.isEnabled(64))
            trace.debug(sBusy);
        m_queuedRoute = route;
        m_queuedNumber = m_numberToCalc;
    } else {
        if (trace.isEnabled(64))
            trace.debug(sStart);
        m_distances.resize(0, 0);
        m_received = 0;
        m_ctrl->m_navAppProxy->requestRRD_StartCalculation(route);
    }
}

void CSPHNavRRDCtrl::updateCalculatedInfo()
{
    int state;
    CNavRrdInfo info = m_ctrl->m_navAppProxy->getRRD_CalculatedInfo(state);
    if (state == NAV_STATE_VALID) {
        m_distances.append(info.m_distance);
        m_ctrl->updateRrdDistances(m_distances);
        m_received++;
        CHBTrace trace(&traceRRDListener);
        if (trace.isEnabled(64))
            trace.debug(sCalculatedInfo, info.toString().c_str(), m_received, m_numberToCalc);
        if (m_received == m_numberToCalc) {
            m_distances.resize(0, 0);
            m_received = 0;
            m_numberToCalc = 0;
        }
    } else {
        CHBTrace trace(&traceRRDListener);
        if (trace.isEnabled(2))
            trace.critical(sCalculatedInfoError);
    }
}

void CSPHNavRRDCtrl::requestRrdStartCalculationForPosition(const CHBList<CHBString> &positions)
{
    CHBTrace trace(&traceRRDCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestForPosition);
    if (isRrdSupported()) {
        CNavPoiPositionList list;
        int valid = 1;
        for (unsigned char i = 0; i < positions.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sPositionString, i + 1, positions.count(), positions[i].c_str());
            CNavPoiPosition position;
            position.m_longitude = 0;
            position.m_latitude = 0;
            if (positions[i].length() == 0) {
                if (trace.isEnabled(2))
                    trace.critical(sPositionEmpty, i + 1, positions.count());
                valid = 0;
            } else {
                sscanf(positions[i].c_str(), sTwoLongs, &position.m_longitude, &position.m_latitude);
                if (trace.isEnabled(64))
                    trace.debug(sPosition, i + 1, positions.count() + 1, position.m_longitude, position.m_latitude);
                if (position.m_longitude || position.m_latitude) {
                    list.append(position);
                } else {
                    if (trace.isEnabled(2))
                        trace.critical(sPositionZero, i + 1, positions.count());
                    valid = 0;
                }
            }
        }
        if (valid) {
            startCalculation(list);
        } else if (trace.isEnabled(2)) {
            trace.critical(sNotStarted);
        }
    }
}
