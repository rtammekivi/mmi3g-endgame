#ifndef CGNAVDEVLICHECKLASTSM_H
#define CGNAVDEVLICHECKLASTSM_H

#pragma interface

#include "CGNavDevStateMachines.h"
#include "CGNavDevValueListGet.h"
#include "CGNavDevValueSpellGet.h"

class CGNavDevLICheckLastSM : public CGNavDevMachine, public CGNavDevValueSpellListener, public CGNavDevValueListListener {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_IDLE,
        STATE_WAITING_FOR_LIST_AND_SPELLER,
        STATE_WAITING_FOR_LIST,
        STATE_WAITING_FOR_SPELLER
    };
    enum Result {
        RESULT_ERROR,
        RESULT_AMBIGUOUS,
        RESULT_REFINEMENT_NECESSARY,
        RESULT_EXTENDABLE,
        RESULT_COMPLETE
    };

    explicit CGNavDevLICheckLastSM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d97590");
    virtual ~CGNavDevLICheckLastSM();
    virtual void reset();
    virtual void checkLastLocationDescriptor(const CNavLocation &location) __asm__("FUN_08d97af0");
    virtual void processValueSpellGet(CGNavDevValueSpellGet *command) __asm__("FUN_08d976fc");
    virtual void processValueSpellGetError(CGNavDevValueSpellGet *command);
    virtual void processValueSpellGetRelease();
    virtual void processValueListGet(CGNavDevValueListGet *command) __asm__("FUN_08d97f14");
    virtual void processValueListGetError(CGNavDevValueListGet *command);
    virtual void processValueListGetRelease();
    virtual void processValueListGetEnd(CGNavDevValueListGet *command);
    virtual const char *stateName() const __asm__("FUN_08d97690");
    virtual void clearResult();
    virtual void writeResult() __asm__("FUN_08d9796c");

private:
    CGNavDevValueListGet m_valueListGet;
    CGNavDevValueSpellGet m_valueSpellGet;
    CNavLocation m_location;
    int m_isFullMatch;
    int m_hasNoValidCharacters;
    int m_isListEmpty;
    int m_isListAmbiguous;
    int m_isRefinementNecessary;
    int m_hasError;
    int m_isIncomplete;
};

#endif
