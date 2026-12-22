#ifndef CGNAVDEVZIPCODEEXPANDERSM_H
#define CGNAVDEVZIPCODEEXPANDERSM_H

#pragma interface

#include "CGNavDevStateMachines.h"
#include "CGNavDevValueListGet.h"

class CGNavDevZipCodeExpanderSM : public CGNavDevMachine, public CGNavDevValueListListener {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_IDLE,
        STATE_GETTING_TOWN_LIST,
        STATE_GETTING_STREET_LIST
    };

    CGNavDevZipCodeExpanderSM(CGNavDevCtrl *controller, int usesStreets);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d90c98");
    virtual CHBString stateText() const;
    virtual ~CGNavDevZipCodeExpanderSM();
    virtual void expandZipCode(const CNavLocation &location) __asm__("FUN_08d90f70");
    virtual void processValueListGet(CGNavDevValueListGet *command) __asm__("FUN_08d9140c");
    virtual void processValueListGetError(CGNavDevValueListGet *command) __asm__("FUN_08d90e88");
    virtual void processValueListGetRelease();
    virtual void processValueListGetEnd(CGNavDevValueListGet *command);
    virtual const char *stateName() const __asm__("FUN_08d90db4");

private:
    int isUnique(const CGNavDevValueList *values, CHBString &text) __asm__("FUN_08d9125c");
    void reportResult(CHBTrace &trace);

    CGNavDevValueListGet m_valueListGet;
    int m_isTownUnique;
    int m_isStreetUnique;
    int m_isNavigable;
    CNavLocation m_location;
    CHBString m_street;
    CHBString m_town;
    int m_usesStreets;
};

#endif
