#ifndef CGAPLISTENER_H
#define CGAPLISTENER_H

#pragma interface

#include "CGcfMessage.h"

struct SGapEntry {
    char *m_name;
    unsigned char m_type;
    unsigned char m_value;
};

class CGapListener {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual int respHistory(int rc, const SGapEntry *entries, int count, void *cookie);
};

int respHistory(CGapListener *listener, int rc, void *cookie, GCFStruct *gcf) __asm__("FUN_0922b34c");

#endif
