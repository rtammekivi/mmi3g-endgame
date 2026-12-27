#ifndef CGNAVAPPPOIINPUTSM_H
#define CGNAVAPPPOIINPUTSM_H

#pragma interface

#include "CGNavAppSM.h"

enum {
    POI_ENTER_BY_NAME = 36,
    POI_SET_INPUT = 39,
    POI_ENTER_BY_PHONE_NUMBER = 40,
    POI_SELECT_LIST_ITEM = 41,
    POI_DELETE_ALL_CHARACTERS = 42,
    POI_UNDO_CHARACTER = 43,
    POI_RESTORE_STATE = 47,
    POI_GET_DETAILS = 48,
    POI_ENTER_BY_LD = 49,
    POI_ENTER_BY_SURROUNDING = 50,
    POI_ENTER_BY_ROUTE = 51,
    POI_REQUEST_VALUE_LIST_BY_INDEX = 61,
    POI_ENTER = 62,
    POI_ENTER_BY_GEO_INDEX = 63
};

enum {
    POI_MODE_ALL = 1,
    POI_MODE_NAME = 2,
    POI_MODE_PHONE_NUMBER = 3,
    POI_MODE_LD = 4,
    POI_MODE_ROUTE = 5,
    POI_MODE_SURROUNDING = 6,
    POI_MODE_GEO_INDEX = 7
};

enum {
    POI_AT_POSITION = 0,
    POI_AT_VEHICLE = 1,
    POI_AT_NEXT_DESTINATION = 2,
    POI_AT_FINAL_DESTINATION = 3
};

class CHBInputStream;
class CMostStream;

class CGNavPoiInputState {
public:
    CGNavPoiInputState();
    virtual ~CGNavPoiInputState();
    CGNavPoiInputState &operator=(const CGNavPoiInputState &other) __asm__("FUN_08142700");

    CNavStringList m_undoStack;
    CHBString m_validCharacters;
    CHBString m_input;
    int m_isBusy;
    CNavLocation m_currentLD;
    CHBString m_shownInput;
    int m_criterion;
    CNavLocation m_selectedLD;
    CNavLocationDetails m_selectedDetails;
    int m_isActive;
    int m_isFullMatch;
    int m_isSpellable;
    int m_isUndoAvailable;
    int m_isValidDestination;
    int m_mode;
    int m_sortOrder;
    CHBString m_shownCharacters;
    CNavValueList m_values;
    unsigned m_valueCount;
};

CMostStream &operator<<(CMostStream &stream, const CGNavPoiInputState &state) __asm__("FUN_08141ef4");
CHBInputStream &operator>>(CHBInputStream &stream, CGNavPoiInputState &state) __asm__("FUN_08144840");

int hasPoiCriterion(const CNavLocation &location) __asm__("FUN_0813ed60");
int arePoiValuesFilled(const CNavLocation &location) __asm__("FUN_0813edb4");
void rotateName(const CHBString &characters, CHBString &result) __asm__("FUN_0813fb34");

class CGNavPoiInputInterface {
public:
    CGNavPoiInputInterface();
    virtual void onBootstrapEvent(int event) = 0;
    virtual void enter(const CNavLocation &location) = 0;
    virtual void enterByGeoIndex(const int &origin, const CNavGeoPos &position, const CNavLocation &index, const CNavLocation &selection) = 0;
    virtual void enterByLD(const CNavLocation &location, const CNavLocation &selection) = 0;
    virtual void enterByName(const CNavLocation &location, const CNavLocation &selection) = 0;
    virtual void enterByPhoneNumber(const CNavLocation &location) = 0;
    virtual void enterByRoute(const unsigned &corridor, const unsigned &radius, const CNavLocation &selection, const int &isPoiPosition) = 0;
    virtual void enterBySurrounding(const CNavGeoPos &position, const int &origin, const unsigned &radius, const CNavLocation &selection) = 0;
    virtual void getDetails(int index) = 0;
    virtual void saveState(int isSaved) = 0;
    virtual void restoreState(CHBInputStream &state) = 0;
    virtual void addCharacter(const CHBString &character) = 0;
    virtual void deleteAllCharacters() = 0;
    virtual void undoCharacter() = 0;
    virtual void selectInput(int isRefined) = 0;
    virtual void selectListItem(int index, int isRefined) = 0;
    virtual void setInput(const CHBString &input, int isSelected, int isRefined) = 0;
    virtual void requestValueList(const CHBString &text, int direction, int isInputUsed) = 0;
    virtual void requestValueListByIndex(unsigned index, int direction, int isInputUsed) = 0;
    virtual void setSortOrder(int sortOrder) = 0;
};

class CGNavAppPoiInputSM : public CGNavAppSM, public CGNavPoiInputInterface, public CSGNavAppEventListener {
public:
    CGNavAppPoiInputSM(CGNavAppBase *app, int isListNarrowed, int isValueCountUsed, int isNameRotated, int isListItemAutoSelected, int isCategoryUsed, const CHBString &wildcard, int pageSize);
    virtual ~CGNavAppPoiInputSM();
    virtual void addCharacter(const CHBString &character) __asm__("FUN_0813ee44");
    virtual void enter(const CNavLocation &location) __asm__("FUN_08144598");
    virtual void enterByGeoIndex(const int &origin, const CNavGeoPos &position, const CNavLocation &index, const CNavLocation &selection) __asm__("FUN_08144130");
    virtual void enterByLD(const CNavLocation &location, const CNavLocation &selection) __asm__("FUN_08143dc0");
    virtual void enterByName(const CNavLocation &location, const CNavLocation &selection) __asm__("FUN_08143b24");
    virtual void enterByPhoneNumber(const CNavLocation &location) __asm__("FUN_08143888");
    virtual void enterByRoute(const unsigned &corridor, const unsigned &radius, const CNavLocation &selection, const int &isPoiPosition) __asm__("FUN_08143424");
    virtual void enterBySurrounding(const CNavGeoPos &position, const int &origin, const unsigned &radius, const CNavLocation &selection) __asm__("FUN_08142e74");
    virtual void getDetails(int index) __asm__("FUN_081405b4");
    virtual void onBootstrapEvent(int event) __asm__("FUN_0813ed24");
    virtual void saveState(int isSaved) __asm__("FUN_08142010");
    virtual void restoreState(CHBInputStream &state) __asm__("FUN_0814495c");
    virtual void deleteAllCharacters() __asm__("FUN_08142d2c");
    virtual void undoCharacter() __asm__("FUN_08140820");
    virtual void selectInput(int isRefined) __asm__("FUN_0813f020");
    virtual void selectListItem(int index, int isRefined) __asm__("FUN_08142970");
    virtual void setInput(const CHBString &input, int isSelected, int isRefined) __asm__("FUN_08142854");
    virtual void requestValueList(const CHBString &text, int direction, int isInputUsed) __asm__("FUN_0813f10c");
    virtual void requestValueListByIndex(unsigned index, int direction, int isInputUsed) __asm__("FUN_081403bc");
    virtual void setSortOrder(int sortOrder) __asm__("FUN_0813f1fc");
    virtual void requestSpellResult() __asm__("FUN_0813f2a8");
    virtual void requestFirstValueList(const CHBString &text, int direction) __asm__("FUN_0813f2e0");
    virtual void requestValues(const CHBString &text, int direction, int count) __asm__("FUN_0813fbe4");
    virtual void requestValueCount() __asm__("FUN_0813f338");
    virtual void requestDetails(const CNavLocation &location) __asm__("FUN_0813f3b4");
    virtual int selectCurrentInput(int isRefined) __asm__("FUN_08140108");
    virtual int isSpellable() __asm__("FUN_0813f748");
    virtual int isValueListAvailable() __asm__("FUN_0813f7cc");
    virtual int getValueListSortOrder() __asm__("FUN_0813f5e8");
    virtual void spell() __asm__("FUN_0813f80c");
    virtual void quitSpeller() __asm__("FUN_08141c44");
    virtual void beginOperation(int operation) __asm__("FUN_081427ec");
    void setSelectedDetails(const CNavLocationDetails &details) { m_state.m_selectedDetails = details; }
    virtual void checkDone() __asm__("FUN_08142098");
    virtual void updateValidCharacters(const CHBString &characters, int isFullMatch, const CHBString &input) __asm__("FUN_08144b90");
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_08140b38");

private:
    void setCurrentName(const CHBString &name) { m_state.m_currentLD.entry(m_state.m_currentLD.size() - 1).setName(name); }

    int m_isListNarrowed;
    int m_isValueCountUsed;
    int m_isNameRotated;
    int m_operation;
    int m_isSpellerDataPending;
    int m_isValueListPending;
    int m_isValueCountPending;
    int m_isDetailsPending;
    int m_isListItemSelected;
    unsigned m_result;
    int m_isInputSelected;
    int m_isInputRefined;
    CNavLocation m_detailsLD;
    CNavLocation m_details;
    int m_isListItemAutoSelected;
    int m_isCategoryUsed;
    int m_isNameSearch;
    CHBString m_wildcard;
    int m_pageSize;
    int m_valueListRequestCount;
    int m_direction;
    CGNavPoiInputState m_state;
    CGNavPoiInputState m_savedState;
};

#endif
