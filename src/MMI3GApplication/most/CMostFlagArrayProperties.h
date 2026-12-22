#ifndef CMOSTFLAGARRAYPROPERTIES_H
#define CMOSTFLAGARRAYPROPERTIES_H

#pragma interface

#include "CMostArrayProperty.h"

class CMostArray473 : public CMostArrayProperty {
public:
    CMostArray473();
    virtual ~CMostArray473();
    virtual void resize(unsigned rows) __asm__("FUN_081aba40");
    virtual void reset() __asm__("FUN_081a98a8");

private:
    CMostFlagVector m_column0;
    CMostNumberVector m_column1;
    CMostNumberVector m_column2;
};

class CMostArray264 : public CMostArrayProperty {
public:
    CMostArray264();
    virtual ~CMostArray264();
    virtual void resize(unsigned rows) __asm__("FUN_081abbc0");
    virtual void reset() __asm__("FUN_081a9954");

private:
    CMostFlagVector m_column0;
    CMostNumberVector m_column1;
    CMostNumberVector m_column2;
};

#endif
