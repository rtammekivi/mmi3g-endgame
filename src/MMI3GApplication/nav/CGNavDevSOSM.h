#ifndef CGNAVDEVSOSM_H
#define CGNAVDEVSOSM_H

#pragma interface

#include "CGNavDevStateMachines.h"
#include "CGNavDevVicinityDescriptionGet.h"

template <> CGNavDevVicinityDescriptionGet &CHBList<CGNavDevVicinityDescriptionGet>::operator[](int i) __asm__("FUN_08d927b0");
template <> void CHBList<CGNavDevVicinityDescriptionGet>::append(const CGNavDevVicinityDescriptionGet &value) __asm__("FUN_08d92b58");
template <> void CHBList<CGNavDevVicinityDescriptionGet>::remove(int first, int last) __asm__("FUN_08d927ec");

class CGNavDevSOSM : public CGNavDevMachine, public CGNavDevVicinityListener {
public:
    enum State {
        STATE_IDLE,
        STATE_WAITING_FOR_DESCRIPTION
    };

    explicit CGNavDevSOSM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d92208");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d91ca0");
    virtual CHBString stateText() const __asm__("FUN_08d91fdc");
    virtual ~CGNavDevSOSM();
    virtual void getVicinityDescription(const CNavLocation &location, const int &useSignpost, const int &options, int requestHandle) __asm__("FUN_08d92b74");
    virtual void processVicinityDescription(CGNavDevVicinityDescriptionGet *command) __asm__("FUN_08d91d7c");
    virtual void processVicinityDescriptionError(CGNavDevVicinityDescriptionGet *command) __asm__("FUN_08d92684");
    virtual void processVicinityDescriptionRelease() __asm__("FUN_08d9286c");

private:
    CGNavDevVicinityDescriptionGet m_vicinityDescriptionGet;
    CHBList<CGNavDevVicinityDescriptionGet> m_requests;
};

#endif
