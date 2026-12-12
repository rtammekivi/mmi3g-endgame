#ifndef NDR_CCOMPONENT_H
#define NDR_CCOMPONENT_H

#pragma interface

#include "CIOSObject.h"

class CComponent : public CIOSObject {
public:
    CComponent(int id, const char *name, const char *b, const char *c);
    virtual ~CComponent();
    virtual int isA(const void *type) __asm__("FUN_080897ec");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_080580b4");
    virtual const char *className() __asm__("FUN_080883c0");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0808976c");
};

class CSeAct : public CComponent {
public:
    CSeAct(int id, const char *name, const char *b, const char *c);
    virtual ~CSeAct();
    virtual int update(const CValue &v, int id) __asm__("FUN_080882a4");
    virtual int isA(const void *type) __asm__("FUN_0808827c");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_080580dc");
    virtual const char *className() __asm__("FUN_080880b8");
    virtual int reconstruct(const CValue &v) __asm__("FUN_080881b4");
    virtual void setValid(const CValue &v) __asm__("FUN_08088240");

    int mInvalid;
};

#endif
