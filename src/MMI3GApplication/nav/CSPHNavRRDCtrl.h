#ifndef CSPHNAVRRDCTRL_H
#define CSPHNAVRRDCTRL_H

#pragma interface
#include "CHBList.h"
#include "CHBTrace.h"
#include "CSGNavProxies.h"

template <> CHBList<long>::CHBList();
template <> CHBList<long>::~CHBList();
template <> void CHBList<long>::append(const long &value) __asm__("FUN_0806dfe8");
template <> void CHBList<long>::resize(int n, const long &fill) __asm__("FUN_0806de7c");

class CNavPoiPosition {
public:
    CNavPoiPosition();
    ~CNavPoiPosition();

private:
    CHBString m_0;
    int m_4[5];

public:
    long m_longitude;
    long m_latitude;

private:
    CHBString m_32;
    int m_36[4];
    CHBString m_52;
    CHBString m_56;
};

class CNavPoiPositionList {
public:
    CNavPoiPositionList();
    ~CNavPoiPositionList();
    void append(const CNavPoiPosition &position) __asm__("FUN_08593398");

private:
    int m_data[20];
};

template <> const CHBString &CHBList<CHBString>::operator[](int index) const __asm__("FUN_0806c590");

class CSPHNavRRDCtrl {
public:
    CSPHNavRRDCtrl(CSPHNavPresCtrl *ctrl);
    virtual ~CSPHNavRRDCtrl();
    bool isRrdSupported() __asm__("FUN_08592884");
    bool isAnchorInThePOIList(const CHBString &anchor, int &index) __asm__("FUN_0859293c");
    void startQueuedRequest(int state) __asm__("FUN_08592b78");
    void startCalculation(const CNavValueList &list, int first, unsigned count) __asm__("FUN_08592c24");
    void startCalculation(const CNavPoiPositionList &positions) __asm__("FUN_08592e5c");
    void updateCalculatedInfo() __asm__("FUN_085930f0");
    void requestRrdStartCalculationForPosition(const CHBList<CHBString> &positions) __asm__("FUN_085933b4");
    void startCalculationFrom(int index) __asm__("FUN_08592f04");
    void requestRrdStartCalculation(const CHBString &anchor, const int &numberToCalc) __asm__("FUN_08592f98");

private:
    CSPHNavPresCtrl *m_ctrl;
    CHBList<long> m_distances;
    unsigned char m_received;
    unsigned char m_numberToCalc;
    unsigned m_poiCount;
    int m_anchorPending;
    CNavValueList m_poiList;
    CHBString m_anchor;
    CNavRoute m_queuedRoute;
    unsigned char m_queuedNumber;
};

#endif
