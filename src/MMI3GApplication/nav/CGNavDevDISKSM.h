#ifndef CGNAVDEVDISKSM_H
#define CGNAVDEVDISKSM_H

#pragma interface

#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"

class CGNavDevDISKSM : public CGNavDevMachine {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_CONNECTED,
        STATE_CANCELLING_REQUEST
    };
    enum Request {
        REQUEST_NONE,
        REQUEST_SOFT,
        REQUEST_HARD
    };

    explicit CGNavDevDISKSM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d9f68c");
    virtual CHBString stateText() const __asm__("FUN_08d9fa68");
    virtual ~CGNavDevDISKSM();
    virtual void cancelRequest() __asm__("FUN_08d9f4e8");
    virtual const char *stateName() const __asm__("FUN_08d9fa20");
    virtual void reportRequest() __asm__("FUN_08d9f964");

private:
    int m_isSoftRequest;
    int m_isHardRequest;
    int m_isDiscOccupied;
    int m_isDataLoading;
};

#endif
