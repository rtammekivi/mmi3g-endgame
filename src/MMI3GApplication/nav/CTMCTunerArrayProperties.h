#ifndef CTMCTUNERARRAYPROPERTIES_H
#define CTMCTUNERARRAYPROPERTIES_H

#include "../most/CMostArrayProperty.h"

#pragma interface

class CMostStreamVector : public CMostFieldVector {
public:
    CMostStreamVector();
};

class CTMCStationListProperty : public CMostArrayProperty {
public:
    CTMCStationListProperty();
    virtual ~CTMCStationListProperty();
    virtual void resize(unsigned rows) __asm__("FUN_081b9c08");
    void reset() __asm__("FUN_081b923c");

private:
    CMostFlagVector m_column0;
    CMostNumberVector m_column1;
    CMostStringVector m_column2;
    CMostNumberVector m_column3;
    CMostStreamVector m_column4;
    CMostNumberVector m_column5;
};

class CTMCServiceListProperty : public CMostArrayProperty {
public:
    CTMCServiceListProperty();
    virtual ~CTMCServiceListProperty();
    virtual void resize(unsigned rows) __asm__("FUN_081b9f94");
    void reset() __asm__("FUN_081b9364");

private:
    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostStreamVector m_column2;
    CMostNumberVector m_column3;
};

#endif
