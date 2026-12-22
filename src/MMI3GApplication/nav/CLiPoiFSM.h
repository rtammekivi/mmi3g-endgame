#ifndef CLIPOIFSM_H
#define CLIPOIFSM_H

#pragma interface
#include "CNavLocation.h"

class LiPoiAh;

class CNavPoiCategory {
public:
    CNavPoiCategory();

private:
    int m_data[6];
};

class CLiPoiFSM {
public:
    enum { STATE_INIT = 1, STATE_IDLE = 2, STATE_POI_IDLE = 27, STATE_NONE = 54 };

    CLiPoiFSM(LiPoiAh *handler);
    virtual ~CLiPoiFSM();

private:
    LiPoiAh *m_handler;
    int m_history[55];
    int m_state;
    int m_active;
    int m_236;
    int m_240;
    int m_244;
    int m_248;
    CHBString m_252;
    CHBString m_256;
    CHBString m_260;
    CHBString m_264;
    short m_268;
    int m_272;
    CHBString m_276;
    int m_280;
    int m_284;
    CNavPoiCategory m_category;
    CHBString m_312;
    CHBString m_316;
    int m_320;
    CHBString m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    int m_344;
    CNavLocation m_348;
    CNavLocation m_380;
    CNavLocation m_412;
    CNavLocation m_444;
    int m_476;
    CNavGeoPos m_position;
    CNavLocation m_488;
    CNavLocation m_520;

public:
    CNavLocation m_detailLocation;

private:
    CNavLocation m_584;
    int m_616;
    int m_620;
    CNavLocationEntry m_624;
    int m_644;
    int m_648;
    CNavLocationEntry m_652;
    CNavLocation m_672;

public:
    CNavLocation m_transformLocation;

private:
    CNavLocation m_736;
    int m_768[2];
    CHBString m_776;
    int m_780;
    int m_784;
    int m_788;
    CNavLocation m_792;

public:
    int m_positionReplaced;
};

#endif
