#ifndef CGNAVDEVLISM_H
#define CGNAVDEVLISM_H

#pragma interface

#include "CGNavDevRGSM.h"
#include "CGNavDevSelectionCriteriaGet.h"
#include "CGNavDevTransformGet.h"
#include "CGNavDevValueCountGet.h"
#include "CGNavDevValueListGet.h"
#include "CGNavDevValueSpellGet.h"

template <> CHBList<CGNavDevDetailGet>::CHBList();
template <> CHBList<CGNavDevDetailGet>::~CHBList();
template <> CGNavDevDetailGet &CHBList<CGNavDevDetailGet>::operator[](int i) __asm__("FUN_08d99960");
template <> void CHBList<CGNavDevDetailGet>::append(const CGNavDevDetailGet &value) __asm__("FUN_08d9bb14");
template <> void CHBList<CGNavDevDetailGet>::remove(int first, int last) __asm__("FUN_08d99bd8");
template <> CHBList<CGNavDevValueListGet>::CHBList();
template <> CHBList<CGNavDevValueListGet>::~CHBList();
template <> CGNavDevValueListGet &CHBList<CGNavDevValueListGet>::operator[](int i) __asm__("FUN_08d99ba0");
template <> void CHBList<CGNavDevValueListGet>::append(const CGNavDevValueListGet &value) __asm__("FUN_08d9afc4");
template <> void CHBList<CGNavDevValueListGet>::remove(int first, int last) __asm__("FUN_08d9a2c4");
template <> CHBList<CGNavDevValueSpellGet>::CHBList();
template <> CHBList<CGNavDevValueSpellGet>::~CHBList();
template <> CGNavDevValueSpellGet &CHBList<CGNavDevValueSpellGet>::operator[](int i) __asm__("FUN_08d999d0");
template <> void CHBList<CGNavDevValueSpellGet>::append(const CGNavDevValueSpellGet &value) __asm__("FUN_08d9b42c");
template <> void CHBList<CGNavDevValueSpellGet>::remove(int first, int last) __asm__("FUN_08d99d68");
template <> CHBList<CGNavDevTransformGet>::CHBList();
template <> CHBList<CGNavDevTransformGet>::~CHBList();
template <> CGNavDevTransformGet &CHBList<CGNavDevTransformGet>::operator[](int i) __asm__("FUN_08d99998");
template <> void CHBList<CGNavDevTransformGet>::append(const CGNavDevTransformGet &value) __asm__("FUN_08d9be88");
template <> void CHBList<CGNavDevTransformGet>::remove(int first, int last) __asm__("FUN_08d99efc");
template <> CHBList<CGNavDevValueCountGet>::CHBList();
template <> CHBList<CGNavDevValueCountGet>::~CHBList();
template <> CGNavDevValueCountGet &CHBList<CGNavDevValueCountGet>::operator[](int i) __asm__("FUN_08d998f0");
template <> void CHBList<CGNavDevValueCountGet>::append(const CGNavDevValueCountGet &value) __asm__("FUN_08d9c1f8");
template <> void CHBList<CGNavDevValueCountGet>::remove(int first, int last) __asm__("FUN_08d9a08c");
template <> CHBList<CGNavDevSelectionCriteriaGet>::CHBList();
template <> CHBList<CGNavDevSelectionCriteriaGet>::~CHBList();
template <> CGNavDevSelectionCriteriaGet &CHBList<CGNavDevSelectionCriteriaGet>::operator[](int i) __asm__("FUN_08d99928");
template <> void CHBList<CGNavDevSelectionCriteriaGet>::append(const CGNavDevSelectionCriteriaGet &value) __asm__("FUN_08d9b7a0");
template <> void CHBList<CGNavDevSelectionCriteriaGet>::remove(int first, int last) __asm__("FUN_08d9a4a8");

class CGNavDevLISM : public CGNavDevMachine, public CGNavDevCommandListener, public CGNavDevValueListListener, public CGNavDevValueSpellListener, public CGNavDevTransformListener, public CGNavDevValueCountListener, public CGNavDevSelectionCriteriaListener {
public:
    enum State {
        STATE_CONNECTED,
        STATE_GETTING_VALUE_LIST,
        STATE_GETTING_SPELLER_DATA,
        STATE_GETTING_SELECTION_CRITERIA,
        STATE_GETTING_DETAILS,
        STATE_GETTING_VALUE_COUNT,
        STATE_TRANSFORMING
    };

    explicit CGNavDevLISM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d9c384");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d99700");
    virtual CHBString stateText() const __asm__("FUN_08d98aa0");
    virtual ~CGNavDevLISM();
    virtual void getValueList(const CNavLocation &location, const int &nextPage, const int &sortOrder, const int &additionalInfo, const int &matchForReduction, const CHBString &details, const int &maximum, int requestHandle) __asm__("FUN_08d9afe0");
    virtual void getValueCount(const CNavLocation &location, int requestHandle) __asm__("FUN_08d9c214");
    virtual void getSpellerData(const CNavLocation &location, int requestHandle) __asm__("FUN_08d9b448");
    virtual void getAvailableSelectionCriteria(const CNavLocation &location, int requestHandle) __asm__("FUN_08d9b7bc");
    virtual void getDetails(const CNavLocation &location, int requestHandle) __asm__("FUN_08d9bb30");
    virtual void transformLocation(const CNavLocation &location, int requestHandle) __asm__("FUN_08d9bea4");
    virtual void tryBestMatch(unsigned char id, const CNavLocation &location) __asm__("FUN_08d98364");
    virtual void tryBestMatchPlus(int maximumHits, int startIndex, int count, unsigned char options, unsigned char method, int resultOptions, const CNavLocation &location) __asm__("FUN_08d9844c");
    virtual void cancelQueuedRequests() __asm__("FUN_08d9a520");
    virtual void processValueCountGet(CGNavDevValueCountGet *command) __asm__("FUN_08d9861c");
    virtual void processValueCountGetError(CGNavDevValueCountGet *command);
    virtual void processValueCountGetRelease() __asm__("FUN_08d9a110");
    virtual void processSelectionCriteriaGet(CGNavDevSelectionCriteriaGet *command) __asm__("FUN_08d98764");
    virtual void processSelectionCriteriaGetError(CGNavDevSelectionCriteriaGet *command) __asm__("FUN_08d98bd4");
    virtual void processSelectionCriteriaGetRelease() __asm__("FUN_08d9a780");
    virtual void processDetailGet(CGNavDevDetailGet *command) __asm__("FUN_08d9962c");
    virtual void processDetailGetError(CGNavDevDetailGet *command);
    virtual void processDetailGetRelease() __asm__("FUN_08d99c5c");
    virtual void processTransformGet(CGNavDevTransformGet *command) __asm__("FUN_08d994a0");
    virtual void processTransformGetError(CGNavDevTransformGet *command);
    virtual void processTransformGetRelease() __asm__("FUN_08d99f80");
    virtual void processValueSpellGet(CGNavDevValueSpellGet *command) __asm__("FUN_08d98800");
    virtual void processValueSpellGetError(CGNavDevValueSpellGet *command) __asm__("FUN_08d988d4");
    virtual void processValueSpellGetRelease() __asm__("FUN_08d99dec");
    virtual void processValueListGet(CGNavDevValueListGet *command) __asm__("FUN_08d9a898");
    virtual void processValueListGetEnd(CGNavDevValueListGet *command) __asm__("FUN_08d989a4");
    virtual void processValueListGetError(CGNavDevValueListGet *command) __asm__("FUN_08d98c80");
    virtual void processValueListGetRelease() __asm__("FUN_08d9a348");

private:
    CGNavDevLISM *self() { return this; }
    int isInState(State flag) const { return ((unsigned)state() >> flag) & 1; }
    void processValueListStatus() __asm__("FUN_08d99a78");

    int m_44;
    int m_48;
    CGNavDevDetailGet m_detailGet;
    CGNavDevValueListGet m_valueListGet;
    CGNavDevValueSpellGet m_valueSpellGet;
    CGNavDevTransformGet m_transformGet;
    CGNavDevValueCountGet m_valueCountGet;
    CGNavDevSelectionCriteriaGet m_selectionCriteriaGet;
    int m_bestMatchHandle;
    int m_bestMatchPlusHandle;
    CHBList<CGNavDevDetailGet> m_detailQueue;
    CHBList<CGNavDevValueListGet> m_listQueue;
    CHBList<CGNavDevValueSpellGet> m_spellQueue;
    CHBList<CGNavDevTransformGet> m_transformQueue;
    CHBList<CGNavDevValueCountGet> m_countQueue;
    CHBList<CGNavDevSelectionCriteriaGet> m_criteriaQueue;
};

#endif
