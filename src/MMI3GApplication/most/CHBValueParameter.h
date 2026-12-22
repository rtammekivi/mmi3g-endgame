#ifndef CHBVALUEPARAMETER_H
#define CHBVALUEPARAMETER_H

#pragma interface
#include "CHBParameter.h"

class CHBValueParameter : public CHBParameter {
public:
    virtual int vf24(int value);
    virtual int vf28(int value);
    virtual int vf2c(int value);
    virtual int vf30(int value);
    virtual int vf34(int value);
    virtual int vf38(int value);
    virtual int vf3c(int value);
    virtual int vf40(int value);
    virtual int vf44(int value);
    virtual int vf48(int value);
    virtual int vf4c(int value);
    virtual int vf50(int value);
    virtual int vf54(int value);
    virtual int vf58(int value);
    virtual int vf5c(int value);
    virtual int vf60(int value);
    virtual int vf64(int value);
};

class CHBValueParameterList {
public:
    CHBValueParameter *&at(int index) __asm__("FUN_0807193c");
};

#endif
