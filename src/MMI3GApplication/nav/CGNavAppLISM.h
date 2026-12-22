#ifndef CGNAVAPPLISM_H
#define CGNAVAPPLISM_H

#pragma interface

#include "CGNavAppSM.h"

enum {
    LD_COUNTRY = 1,
    LD_TOWN = 2,
    LD_STREET = 3,
    LD_JUNCTION = 4,
    LD_HOUSE_NUMBER = 5,
    LD_ZIP_CODE = 6,
    LD_STREET_SECTION = 16,
    LD_DETAIL = 127,
    LD_COUNTRY_ABBREVIATION = 263,
    LD_COUNTRY_SET = 271,
    LD_SPELLER_INPUT = 513,
    LD_COORDINATES = 1280,
    LD_POI = 4096
};

enum {
    LI_SET_CURRENT_LD = 7,
    LI_START_SPELLER = 8,
    LI_ADD_CHARACTER = 9,
    LI_SELECT_INPUT = 10,
    LI_CANCEL_SPELLER = 11,
    LI_UNDO_CHARACTER = 12,
    LI_DELETE_ALL_CHARACTERS = 13,
    LI_SET_INPUT = 14,
    LI_SELECT_LIST_ITEM = 15,
    LI_REQUEST_VALUE_LIST = 17,
    LI_RESTORE_STATE = 21,
    LI_START_MULTI_CRITERIA_SPELLER = 22
};

class CHBInputStream;
class CMostStream;

class CNavHouseNumberRange {
public:
    CNavHouseNumberRange();
    CNavHouseNumberRange(const CHBString &min, const CHBString &max);
    ~CNavHouseNumberRange();
    CNavHouseNumberRange &operator=(const CNavHouseNumberRange &other) __asm__("FUN_08147918");
    bool operator==(const CNavHouseNumberRange &other) const __asm__("FUN_08146f04");

private:
    CHBString m_min;
    CHBString m_max;
};

bool operator==(const CHBList<int> &a, const CHBList<int> &b) __asm__("FUN_081481a8");

class CGNavLIState {
public:
    CGNavLIState();
    virtual ~CGNavLIState();
    CGNavLIState &operator=(const CGNavLIState &other) __asm__("FUN_0814bc48");

    CNavLocation m_spellerLD;
    CNavLocation m_multiCriteriaLD1;
    CNavLocation m_multiCriteriaLD2;
    CNavStringList m_undoStack;
    CHBString m_validCharacters;
    CHBString m_input;
    int m_isBusy;
    CNavLocation m_currentLD;
    CHBList<int> m_criteria;
    int m_isDetailAvailable;
    int m_isStreetInCountry;
    int m_isStreetInCity;
    int m_isNavigable;
    int m_isExtendableByStreet;
    int m_isExtendableByTown;
    int m_isSpellerActive;
    CHBString m_shownInput;
    int m_criterion;
    int m_isFullMatch;
    int m_isUndoAvailable;
    CHBString m_shownCharacters;
    unsigned m_valueCount;
    CNavValueList m_values;
    CNavHouseNumberRange m_houseNumberRange;
    int m_criterion1;
    int m_criterion2;
    int m_isMultiCriteria;
    int m_isAmbiguous;
    int m_hasValueList;
};

CMostStream &operator<<(CMostStream &stream, const CGNavLIState &state) __asm__("FUN_0814afc0");
CHBInputStream &operator>>(CHBInputStream &stream, CGNavLIState &state) __asm__("FUN_0814cb04");

int isCityLD(const CNavLocation &location) __asm__("FUN_081481d4");
int isCountryLD(const CNavLocation &location) __asm__("FUN_0814829c");
int isCompleteLD(const CNavLocation &location) __asm__("FUN_08148318");
int removeEmptyPosition(CNavLocation &location) __asm__("FUN_081484ac");
void replaceWildcard(const CHBString &text, CHBString &result) __asm__("FUN_081483fc");
CHBString concatCharacters(const CHBString &first, const CHBString &second) __asm__("FUN_0814794c");

class CGNavAppLIInterface {
public:
    CGNavAppLIInterface();
    virtual void onBootstrapEvent(int event) = 0;
    virtual void saveState(int isSaved) = 0;
    virtual void restoreState(CHBInputStream &state) = 0;
    virtual void setCurrentLD(const CNavLocation &location, const int &isCriteriaUpdated, const int &isValueListRequested) = 0;
    virtual void startSpeller(const int &criterion, const CHBString &input, const int &isZipCodeIgnored, const int &isTownIgnored, const int &isStreetIgnored, const int &isForced) = 0;
    virtual void startMultiCriteriaSpeller(const int &criterion1, const int &criterion2, const CHBString &input, const int &isZipCodeIgnored, const int &isTownIgnored, const int &isStreetIgnored, const int &hasValueList, const int &isForced) = 0;
    virtual void addCharacter(const CHBString &character) = 0;
    virtual void cancelSpeller() = 0;
    virtual void deleteAllCharacters() = 0;
    virtual void undoCharacter() = 0;
    virtual void selectInput() = 0;
    virtual void selectListItem(int index) = 0;
    virtual void setInput(const CHBString &input, int isSelected) = 0;
    virtual void getValueList(const CHBString &text, int direction, int isInputUsed) = 0;
};

class CGNavAppLISM : public CGNavAppSM, public CGNavAppLIInterface, public CSGNavAppEventListener {
public:
    CGNavAppLISM(CGNavAppBase *app, int isListNarrowed, int isValueCountUsed, int isWildcardUsed, int isZipCodeExpanded, int isCriteriaChecked, int isHouseNumberManual, int isHouseNumberRangeUsed, int isStreetNameExpanded, int pageSize);
    virtual ~CGNavAppLISM();
    virtual void onBootstrapEvent(int event) __asm__("FUN_08146fb4");
    virtual void saveState(int isSaved) __asm__("FUN_0814b158");
    virtual void restoreState(CHBInputStream &state) __asm__("FUN_0814cc9c");
    virtual void setCurrentLD(const CNavLocation &location, const int &isCriteriaUpdated, const int &isValueListRequested) __asm__("FUN_0814b2a8");
    virtual void startSpeller(const int &criterion, const CHBString &input, const int &isZipCodeIgnored, const int &isTownIgnored, const int &isStreetIgnored, const int &isForced) __asm__("FUN_0814c894");
    virtual void startMultiCriteriaSpeller(const int &criterion1, const int &criterion2, const CHBString &input, const int &isZipCodeIgnored, const int &isTownIgnored, const int &isStreetIgnored, const int &hasValueList, const int &isForced) __asm__("FUN_0814c564");
    virtual void addCharacter(const CHBString &character) __asm__("FUN_08147010");
    virtual void cancelSpeller() __asm__("FUN_08147224");
    virtual void deleteAllCharacters() __asm__("FUN_0814c3f4");
    virtual void undoCharacter() __asm__("FUN_081497dc");
    virtual void selectInput() __asm__("FUN_0814732c");
    virtual void selectListItem(int index) __asm__("FUN_08149358");
    virtual void setInput(const CHBString &input, int isSelected) __asm__("FUN_0814c2ac");
    virtual void getValueList(const CHBString &text, int direction, int isInputUsed) __asm__("FUN_08147424");
    virtual void requestSelectionCriteria() __asm__("FUN_0814d260");
    virtual void requestNextSelectionCriteria() __asm__("FUN_0814975c");
    virtual void requestCountryAbbreviation() __asm__("FUN_0814759c");
    virtual void requestCountrySetAbbreviation() __asm__("FUN_081475fc");
    virtual void requestSpellerData(int isFirst) __asm__("FUN_0814765c");
    virtual void requestValueList(const CHBString &text, int direction, int count) __asm__("FUN_08147708");
    virtual void requestValues(const CHBString &text, int direction, int count) __asm__("FUN_08148ae4");
    virtual void requestValueCount() __asm__("FUN_08147768");
    virtual void expandZipCode() __asm__("FUN_08147560");
    virtual void requestExpandStreetName() __asm__("FUN_08148cf8");
    virtual void requestHouseNumberRange() __asm__("FUN_08148a48");
    virtual int selectFirstItem() __asm__("FUN_08149160");
    virtual void spell(int isListRequested) __asm__("FUN_081477ec");
    virtual void clearSpeller() __asm__("FUN_0814bfe4");
    virtual void beginOperation(int operation) __asm__("FUN_0814bd84");
    virtual void endOperation(int result) __asm__("FUN_0814815c");
    virtual void checkDone() __asm__("FUN_0814b870");
    virtual void updateValidCharacters(const CHBString &characters, int isFullMatch, const CHBString &input) __asm__("FUN_0814bde0");
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_08149938");
    virtual void onMultiCriteriaData() __asm__("FUN_08147a8c");
    virtual void addCriterion(int criterion, CHBList<int> &criteria) __asm__("FUN_0814b24c");

private:
    void createSpellerLD(const int &criterion, const CHBString &input, int isZipCodeIgnored, int isTownIgnored, int isStreetIgnored, const int &isForced, CNavLocation &location) __asm__("FUN_081485d8");
    CNavLocation withCriterion(const CNavLocation &location, int criterion, const CHBString &input) __asm__("FUN_08148550");
    int hasCriterion(int criterion, CHBList<int> &criteria) __asm__("FUN_081496a0");
    void removeUsedCriteria(const CNavLocation &location, CHBList<int> &criteria) __asm__("FUN_0814839c");

    int m_isListNarrowed;
    int m_isValueCountUsed;
    int m_isWildcardUsed;
    int m_isZipCodeExpanded;
    int m_isCriteriaChecked;
    int m_isHouseNumberManual;
    int m_isHouseNumberRangeUsed;
    int m_isStreetNameExpanded;
    int m_operation;
    int m_isInitial;
    int m_isCriteriaPending;
    int m_isAbbreviationPending;
    int m_isSetAbbreviationPending;
    int m_isSpellerDataPending;
    int m_isValueListPending;
    int m_isValueCountPending;
    int m_isZipCodePending;
    int m_isDetailsPending;
    int m_isStreetNamePending;
    int m_result;
    int m_isInputSelected;
    CHBList<CNavLocation> m_criteriaLDs;
    int m_criteriaRequestCount;
    CNavLocation m_criteriaLD;
    int m_pageSize;
    int m_valueListRequestCount;
    int m_direction;
    CHBString m_firstCharacters;
    int m_isFirstFullMatch;
    CHBString m_firstInput;
    int m_isFirstRequest;
    CGNavLIState m_state;
    CGNavLIState m_savedState;
};

#endif
