#ifndef CNAVSESSIONMETHODS_H
#define CNAVSESSIONMETHODS_H

#pragma interface

#include "CHBFunctionMethod.h"
#include "CHBString.h"

class CNavSessionMethod : public CHBFunctionMethod {
public:
    int markResult(unsigned long long id, CHBParameter *parameter) __asm__("FUN_080ad720");
};

class CNavTripChangeMethod : public CNavSessionMethod {
public:
    virtual void resetSession(CHBMethodSession *session) __asm__("FUN_08e00094");

    int setResult(unsigned long long id, unsigned short result) __asm__("FUN_08e002d4");
};

class CNavRouteStopMethod : public CNavSessionMethod {
public:
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08e04674");

    int setRouteHandle(unsigned long long id, unsigned short routeHandle) __asm__("FUN_08e047c8");
};

class CNavMethoddf2 : public CNavSessionMethod {
public:
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08e081e4");

    int setType(unsigned long long id, unsigned char type) __asm__("FUN_08e084ac");
    int setResponse(unsigned long long id, const CHBMessageStream &response) __asm__("FUN_08e0855c");
};

class CNavMethoddf3 : public CNavSessionMethod {
public:
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08e08a44");
    virtual void resetSession(CHBMethodSession *session) __asm__("FUN_08e08c60");

    int setGroup(unsigned long long id, unsigned group) __asm__("FUN_08e09188");
    int setItem(unsigned long long id, unsigned item) __asm__("FUN_08e09238");
    int setPosition(unsigned long long id, unsigned position) __asm__("FUN_08e092e8");
    int setCount(unsigned long long id, unsigned count) __asm__("FUN_08e09398");
    int setType(unsigned long long id, unsigned char type) __asm__("FUN_08e09448");
    int setResponse(unsigned long long id, const CHBMessageStream &response) __asm__("FUN_08e094f8");
};

class CNavDiagnosisMethod : public CNavSessionMethod {
public:
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08e13248");

    int setResult(unsigned long long id, const CHBString &result) __asm__("FUN_08e13380");
};

class CNavRouteSegmentsMethod : public CNavSessionMethod {
public:
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08e13954");
    virtual void resetSession(CHBMethodSession *session) __asm__("FUN_08e13ac8");

    int setRouteHandle(unsigned long long id, unsigned short routeHandle) __asm__("FUN_08e13d4c");
    int setState(unsigned long long id, unsigned char state) __asm__("FUN_08e13dfc");
    int setSegments(unsigned long long id, const CHBMessageStream &segments) __asm__("FUN_08e13eac");
};

class CNavMethodf7a : public CNavSessionMethod {
public:
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08e15414");
    virtual void resetSession(CHBMethodSession *session) __asm__("FUN_08e155a4");

    int setState(unsigned long long id, unsigned char state) __asm__("FUN_08e15770");
    int setResponse(unsigned long long id, const CHBMessageStream &response) __asm__("FUN_08e15820");
};

class CNavMethodc00 : public CNavSessionMethod {
public:
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08e173d8");
};

class CNavMethodc01 : public CNavSessionMethod {
public:
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08e176a4");
};

#endif
