#ifndef CSPHNAVRRDCTRL_H
#define CSPHNAVRRDCTRL_H

#pragma interface
#include "CHBList.h"
#include "CHBTrace.h"
#include "CSGNavProxies.h"

template <> CHBList<long>::CHBList();
template <> CHBList<long>::~CHBList();
template <> void CHBList<long>::resize(int n, const long &fill) __asm__("FUN_0806de7c");

class CSPHNavRRDCtrl {
public:
    CSPHNavRRDCtrl(CSPHNavPresCtrl *ctrl);
    virtual ~CSPHNavRRDCtrl();
    bool isRrdSupported() __asm__("FUN_08592884");
    bool isAnchorInThePOIList(const CHBString &anchor, int &index) __asm__("FUN_0859293c");
    void startQueuedRequest(int state) __asm__("FUN_08592b78");
    void startCalculationFrom(int index) __asm__("FUN_08592f04");
    void requestRrdStartCalculation(const CHBString &anchor, const int &numberToCalc) __asm__("FUN_08592f98");

private:
    CSPHNavPresCtrl *m_ctrl;
    CHBList<long> m_distances;
    unsigned char m_received;
    unsigned char m_numberToCalc;
    int m_28;
    int m_anchorPending;
    CNavValueList m_poiList;
    CHBString m_anchor;
    CNavRoute m_queuedRoute;
    unsigned char m_queuedNumber;
};

#endif
