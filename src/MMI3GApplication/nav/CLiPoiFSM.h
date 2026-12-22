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
    enum State {
        STATE_ROOT,
        STATE_INIT,
        STATE_IDLE,
        STATE_LI_DELETE_ALL_CHARACTERS,
        STATE_LI_ADD_CHARACTER,
        STATE_LI_REQUEST_VALUE_LIST,
        STATE_LI_SELECT_INPUT,
        STATE_LI_SELECT_LIST_ITEM,
        STATE_LI_SET_INPUT,
        STATE_LI_UNDO_CHARACTER,
        STATE_LI_CANCEL_SPELLER,
        STATE_LI_LI_GET_DETAILS,
        STATE_LI_RESTORE_STATE,
        STATE_LI_SET_CURRENT_LD,
        STATE_LI_START_MULTI_CRITERIA_SPELLER,
        STATE_LI_START_SPELLER,
        STATE_LI_GET_LOCATION_DESCRIPTION_TRANSFORM,
        STATE_LI_GET_DETAILS_FOR_ZIP_STREET,
        STATE_LI_GET_COUTRY_ABBREVIATION_AFTER_TRANSFORM,
        STATE_LI_GET_COUNTRY_ABBREVIATION,
        STATE_LI_GET_DETAILS_STREET_FIRST_WITH_TOWN_REFINEMENT,
        STATE_LI_SET_INPUT_SET_CURRENT_LD,
        STATE_LI_GET_DETAILS_FOR_SET_CURRENT_LD,
        STATE_LI_SET_INPUT_SET_CURRENT_LD2,
        STATE_LI_LANGUAGE_SPELLABLE_CHARACTERS,
        STATE_POI_TOP,
        STATE_POI_ADD_CHARACTER,
        STATE_POI_IDLE,
        STATE_POI_DELETE_ALL_CHARACTERS,
        STATE_POI_REQUEST_VALUE_LIST,
        STATE_POI_SELECT_INPUT,
        STATE_POI_SELECT_LIST_ITEM,
        STATE_POI_SET_INPUT,
        STATE_POI_UNDO_CHARACTER,
        STATE_POI_SELECT_SELECTION_CRITERIA,
        STATE_POI_POI_RESTORE_STATE,
        STATE_POI_LI_GET_DETAILS,
        STATE_POI_SET_CURRENT_LD,
        STATE_POI_GET_LOCATION_DESCRIPTION_TRANSFORM_AFTER_SET_INPUT,
        STATE_LI_SET_CURRENT_LD_AFTER_RESTORE,
        STATE_POI_SET_SORT_ORDER,
        STATE_SET_SORT_ORDER_AFTER_RESTORE_STATE,
        STATE_POI_SET_INPUT_GET_COUNTRY_ABBREV,
        STATE_POI_LANGUAGE_SPELLABLE_CHARACTERS,
        STATE_POI_ENTER_CURRENT_LD,
        STATE_TOP_ENTER_ROUTE_CLASS,
        STATE_TOP_ENTER_CHILD_CATEGORY,
        STATE_TOP_ENTER_CHILD_NAME,
        STATE_TOP_INIT_POISPELLER,
        STATE_TOP_ENTER_CLASS,
        STATE_TOP_ENTER_CATEGORY,
        STATE_TOP_ENTER_NAME,
        STATE_TOP_ENTER_PHONE,
        STATE_TOP_ENTER_TOP_POI,
        STATE_NONE,
    };

    CLiPoiFSM(LiPoiAh *handler);
    virtual ~CLiPoiFSM();

    void liResultReceived() __asm__("FUN_085a7960");
    void poiResultReceived() __asm__("FUN_085a52ec");

private:
    int isInState(int state) const __asm__("FUN_085a4078");
    void exitState(int state) __asm__("FUN_085a40b4");
    void enterState(int state) __asm__("FUN_085a4174");
    void changeState(int parent, int from, int to) __asm__("FUN_085a475c");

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
