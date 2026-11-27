#ifndef CGMMEEXPLOREIMPL_H
#define CGMMEEXPLOREIMPL_H

#include "CHBString.h"
#include "CGMmeZoneNotifyEvent.h"

struct CGMmeExploreStub {
    virtual ~CGMmeExploreStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void onBrowseEvent(const int &event, const unsigned long long &bid);

    void browseEvent(const int &event, const unsigned long long &bid) __asm__("FUN_083f61dc");

    char m_pad4[0x90 - 4];
    CHBString m_name;
};

struct CGMmeExploreImpl {
    char m_pad0[12];
    CGMmeExploreStub m_stub;
    void notifyEvent(const CGMmeZoneNotifyEvent *ev) __asm__("FUN_083f56a8");
};

#endif
