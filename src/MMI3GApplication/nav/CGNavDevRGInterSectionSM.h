#ifndef CGNAVDEVRGINTERSECTIONSM_H
#define CGNAVDEVRGINTERSECTIONSM_H

#pragma interface

#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"

class CGNavDevRGInterSectionSM : public CGNavDevMachine {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_IDLE,
        STATE_WAITING_FOR_DESCRIPTION
    };

    explicit CGNavDevRGInterSectionSM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d9579c");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d95a78");
    virtual ~CGNavDevRGInterSectionSM();
    virtual void getIntersectionDescription(const int &messageId, const int &command, const int &type, const int &flags, const CNavGeoPos &corner1, const CNavGeoPos &corner2, const CNavGeoPos &corner3, const CNavGeoPos &corner4) __asm__("FUN_08d95528");
};

#endif
