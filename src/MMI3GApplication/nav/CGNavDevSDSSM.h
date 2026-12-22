#ifndef CGNAVDEVSDSSM_H
#define CGNAVDEVSDSSM_H

#pragma interface

#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"

class CGNavDevSDSSM : public CGNavDevMachine {
public:
    enum State {
        STATE_IDLE,
        STATE_PREPARING_LIST_FILE,
        STATE_RELEASING_LIST_FILE,
        STATE_GETTING_LIST_INFO,
        STATE_TRANSLATING_LIST
    };

    explicit CGNavDevSDSSM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d93510");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d9332c");
    virtual CHBString stateText() const __asm__("FUN_08d93278");
    virtual ~CGNavDevSDSSM();
    virtual void getListInfo(const CNavLocation &location, const CHBString &infoId, const CHBString &options) __asm__("FUN_08d92e5c");
    virtual void prepareListFile(const CNavLocation &location, const CHBString &path) __asm__("FUN_08d92f94");
    virtual void releaseListFile(const CHBString &fileName) __asm__("FUN_08d930b8");
    virtual void translateList(const CGNavDevTextList &texts, const CHBString &from, const CHBString &to, const CHBString &options) __asm__("FUN_08d93870");
    virtual const char *stateName() const;

private:
    int isInState(State flag) const { return ((unsigned)state() >> flag) & 1; }
};

#endif
