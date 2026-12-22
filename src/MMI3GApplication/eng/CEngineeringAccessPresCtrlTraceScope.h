#ifndef CENGINEERINGACCESSPRESCTRLTRACESCOPE_H
#define CENGINEERINGACCESSPRESCTRLTRACESCOPE_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CEngineeringAccessPresCtrlTraceScope : public CEngineeringAccessPresCtrlBase {
public:
    CEngineeringAccessPresCtrlTraceScope(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlTraceScope();
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_0893aecc");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_0893b440");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_0893b7e0");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_0893b9d8");

    const char *scopeName() __asm__("FUN_0893b698");

private:
    int m_levels[6];
    long m_scope;
};

#endif
