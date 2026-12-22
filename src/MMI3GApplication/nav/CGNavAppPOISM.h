#ifndef CGNAVAPPPOISM_H
#define CGNAVAPPPOISM_H

#pragma interface
#include "CGNavAppStateMachines.h"

int isCategorySelection(const CNavLocation &location) __asm__("FUN_0813f45c");
int isGeoPositionSelection(const CNavLocation &location) __asm__("FUN_0813f620");
int hasCriterionEntry(const CNavLocation &location) __asm__("FUN_0813ed60");
int areValuesFilled(const CNavLocation &location) __asm__("FUN_0813edb4");
void normalizeCharacters(const CHBString &characters, CHBString &result) __asm__("FUN_0813fb34");

class CGNavAppPOIInterface {
public:
    CGNavAppPOIInterface();
    virtual void interfaceSlot0();
    virtual void interfaceSlot1();
    virtual void interfaceSlot2();
    virtual void interfaceSlot3();
    virtual void interfaceSlot4();
    virtual void interfaceSlot5();
    virtual void interfaceSlot6();
    virtual void interfaceSlot7();
    virtual void interfaceSlot8();
    virtual void interfaceSlot9();
    virtual void interfaceSlot10();
    virtual void interfaceSlot11();
    virtual void interfaceSlot12();
    virtual void interfaceSlot13();
    virtual void interfaceSlot14();
    virtual void interfaceSlot15();
    virtual void interfaceSlot16();
    virtual void interfaceSlot17();
    virtual void interfaceSlot18();
    virtual void interfaceSlot19();
};

class CGNavAppListEntryText {
public:
    CHBString toString() const __asm__("FUN_0813faa0");

private:
    CHBString m_text;
    int m_4[5];
    int m_count;
    int m_hasIndex;
    int m_index;
};

class CGNavAppPoiState {
public:
    CGNavAppPoiState();
    ~CGNavAppPoiState();

    int m_0[5];
    CHBString m_availableCharacters;
    CHBString m_input;
    int m_isBusy;
    CNavLocation m_currentLD;
    CHBString m_currentInput;
    int m_criterion;
    int m_72[33];
    int m_isActive;
    int m_isFullMatch;
    int m_isSpellable;
    int m_isUndoAvailable;
    int m_isValidDestination;
    int m_mode;
    int m_sortOrder;
    CHBString m_validCharacters;
    int m_236[22];
    int m_valueListCount;
};

class CGNavAppPOISM : public CGNavAppStateMachine, public CGNavAppPOIInterface, public CSGNavAppEventListener {
public:
    explicit CGNavAppPOISM(CGNavAppImpl *ctrl);
    CGNavAppPOISM(CGNavAppImpl *ctrl, int narrowList, int enableValueCount, int handleNameRotation, int a, int b,
                  const CHBString &wildcard, int pageSize);
    virtual ~CGNavAppPOISM();
    virtual void addCharacter(const CHBString &character) __asm__("FUN_0813ee44");
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void selectInput(int refine) __asm__("FUN_0813f020");
    virtual void slot17();
    virtual void slot18();
    virtual void requestValueList(const CHBString &anchor, int nextPage, int jumpToTopOfList) __asm__("FUN_0813f10c");
    virtual void slot20();
    virtual void setSortOrder(int sortOrder) __asm__("FUN_0813f1fc");
    virtual void requestSpellResult();
    virtual void requestFirstValueList(const CHBString &anchor, int nextPage) __asm__("FUN_0813f2e0");
    virtual void requestValueListByDevCtrl(const CHBString &anchor, int nextPage, int count) __asm__("FUN_0813fbe4");
    virtual void requestValueListCount();
    virtual void requestDetails(const CNavLocation &location) __asm__("FUN_0813f3b4");
    virtual int selectCurrentInput(int refine);
    virtual int isSpellable() __asm__("FUN_0813f748");
    virtual int isValueListAvailable();
    virtual int getValueListSortOrder() __asm__("FUN_0813f5e8");
    virtual void spell() __asm__("FUN_0813f80c");
    virtual void slot32();
    virtual void startRequest(int requestId);
    virtual void finishRequest();
    virtual void slot35();
    virtual void slot36();

protected:
    void setIsSpellable(int isSpellable)
    {
        if (m_state.m_isSpellable != isSpellable) {
            m_state.m_isSpellable = isSpellable;
            m_ctrl->setPOI_IsSpellable(isSpellable);
        }
    }

    void setIsFullMatch(int isFullMatch)
    {
        if (m_state.m_isFullMatch != isFullMatch) {
            m_state.m_isFullMatch = isFullMatch;
            m_ctrl->setPOI_IsFullMatch(isFullMatch);
        }
    }

    void setIsUndoAvailable(int isUndoAvailable)
    {
        if (m_state.m_isUndoAvailable != isUndoAvailable) {
            m_state.m_isUndoAvailable = isUndoAvailable;
            m_ctrl->setPOI_IsUndoAvailable(isUndoAvailable);
        }
    }

    void setIsValidDestination(int isValidDestination)
    {
        if (m_state.m_isValidDestination != isValidDestination) {
            m_state.m_isValidDestination = isValidDestination;
            m_ctrl->setPOI_IsValidDestination(isValidDestination);
        }
    }

    void setValueListCount(int count)
    {
        if (m_state.m_valueListCount != count) {
            m_state.m_valueListCount = count;
            m_ctrl->setPOI_ValueListCount(count);
        }
    }

    void setIsBusy(int isBusy)
    {
        if (m_state.m_isBusy != isBusy) {
            m_state.m_isBusy = isBusy;
            m_ctrl->setPOI_IsBusy(isBusy);
        }
    }

    int m_isRefined;
    int m_32;
    int m_isWildcardEnabled;
    int m_requestId;
    int m_44;
    int m_isListRequested;
    int m_52;
    int m_isDetailsRequested;
    int m_60[4];
    CNavLocation m_detailLocation;
    CNavLocation m_location;
    int m_140[3];
    CHBString m_anchor;
    int m_pageSize;
    int m_receivedPages;
    int m_nextPage;
    CGNavAppPoiState m_state;
    CGNavAppPoiState m_savedState;
};

#endif
