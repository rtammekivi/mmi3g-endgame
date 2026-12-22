#ifndef CHBFUNCTIONARRAYWINDOWS_H
#define CHBFUNCTIONARRAYWINDOWS_H

#pragma interface
#include "CHBFunctionWindowMethod.h"

class CHBFunctionDynArrayIns : public CHBFunctionWindowMethod {
public:
    virtual void sendErrorAck(long long handle, int code, const CHBMessageStream &info) __asm__("FUN_09240cc0");
};

class CHBFunctionDestroyArrayWindow : public CHBFunctionWindowMethod {
public:
    virtual void sendErrorAck(long long handle, int code, const CHBMessageStream &info) __asm__("FUN_09241aac");
};

class CHBFunctionCreateArrayWindow : public CHBFunctionWindowMethod {
public:
    virtual void sendErrorAck(long long handle, int code, const CHBMessageStream &info) __asm__("FUN_092422d8");
};

#endif
