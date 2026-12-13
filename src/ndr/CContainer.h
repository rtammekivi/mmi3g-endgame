#ifndef NDR_CCONTAINER_H
#define NDR_CCONTAINER_H

#pragma interface

#include "CIOSObject.h"
#include "TList.h"

class CContainer : public CIOSObject {
public:
    CContainer(int id, const char *name, const char *b);
    virtual ~CContainer();
    virtual CValue &name() __asm__("FUN_08045d68");
    virtual CValue &v68() __asm__("FUN_08045e10");
    virtual CValue &v52() __asm__("FUN_08045eb0");
    virtual CValue &value(int id) __asm__("FUN_08045cb8");
    virtual int set(const CValue &v) __asm__("FUN_08046014");
    virtual CValue &get() __asm__("FUN_08046124");
    virtual CValue &getChangedValue(int id) __asm__("FUN_08045d0c");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0804358c");
    virtual const char *className() __asm__("FUN_08045988");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_080460e8");
    virtual void addMember(CIOSObject *obj, int listen) __asm__("FUN_080459b0");
    virtual void addMember(int id, CIOSObject *obj, int listen) __asm__("FUN_080463c4");
    virtual CIOSObject *member(int id) __asm__("FUN_08045af4");
    virtual void removeMember(CIOSObject *obj, int listen) __asm__("FUN_080459ec");
    virtual void removeMember(int id, CIOSObject *obj, int listen) __asm__("FUN_08045a5c");
    virtual int setModeAll(unsigned mode) __asm__("FUN_08045f58");
    virtual CValue &changedValues(int key) __asm__("FUN_08045c0c");

    CValue &collect() __asm__("FUN_08045b4c");
    void notifyMembers() __asm__("FUN_08045fce");
    TList<CIOSObject *> *members() __asm__("FUN_08045fbc");
    CValue &val() { return mValue; }

    TList<CIOSObject *> mMembers;
    int mStamp;
};

#endif
