#ifndef CPMMEPRESCTRLPARTS_H
#define CPMMEPRESCTRLPARTS_H

#pragma interface

#include "CHBString.h"

struct STimerEvent;

class CPMMEMediaBaseCtrl {
public:
    virtual ~CPMMEMediaBaseCtrl();
    virtual void mediaBaseSlot0();
    virtual void mediaBaseSlot1();
    virtual void mediaBaseSlot2();
    virtual void mediaBaseSlot3();
    virtual void mediaBaseSlot4();
    virtual void mediaBaseSlot5();
    virtual void mediaBaseSlot6();
    virtual void mediaBaseSlot7();
    virtual void mediaBaseSlot8();
    virtual void mediaBaseSlot9();
    virtual void mediaBaseSlot10();
    virtual void mediaBaseSlot11();
    virtual void mediaBaseSlot12();
    virtual void mediaBaseSlot13();
    virtual void mediaBaseSlot14();
    virtual void mediaBaseSlot15();
    virtual void mediaBaseSlot16();
    virtual void mediaBaseSlot17();
    virtual void mediaBaseSlot18();
    virtual void mediaBaseSlot19();
    virtual void mediaBaseSlot20();
    virtual void mediaBaseSlot21();
    virtual void mediaBaseSlot22();
    virtual void mediaBaseSlot23();
    virtual void mediaBaseSlot24();
    virtual void mediaBaseSlot25();
    virtual void mediaBaseSlot26();
    virtual void mediaBaseSlot27();
    virtual void mediaBaseSlot28();
    virtual void mediaBaseSlot29();
    virtual void mediaBaseSlot30();
    virtual void mediaBaseSlot31();
    virtual void mediaBaseSlot32();
    virtual void mediaBaseSlot33();
    virtual void mediaBaseSlot34();
    virtual void mediaBaseSlot35();
    virtual void mediaBaseSlot36();
    virtual void mediaBaseSlot37();
    virtual void mediaBaseSlot38();

private:
    char m_4[12];
};

class CMediaBaseClient {
public:
    virtual void mediaBaseClientSlot0();
    virtual void mediaBaseClientSlot1();
    virtual void mediaBaseClientSlot2();

private:
    char m_4[12];
};

class CMediaBaseObserver {
public:
    virtual void mediaBaseObserverSlot0();
    virtual void mediaBaseObserverSlot1();
    virtual void mediaBaseObserverSlot2();
};

class CPMMEMediaBase : public CPMMEMediaBaseCtrl, public CMediaBaseClient, public CMediaBaseObserver {
public:
    virtual ~CPMMEMediaBase();
    void onTimer(const STimerEvent &event) __asm__("FUN_0879d344");

private:
    char m_36[84];
};

class CPersistenceClientBase {
public:
    virtual ~CPersistenceClientBase();
    virtual void persistenceSlot0();
    virtual void persistenceSlot1();
    virtual void persistenceSlot2();
    virtual void persistenceSlot3();
    virtual void persistenceSlot4();
    virtual void persistenceSlot5();
    virtual void persistenceSlot6();
    virtual void persistenceSlot7();
    virtual void persistenceSlot8();
    virtual void persistenceSlot9();
    virtual void persistenceSlot10();
    virtual void persistenceSlot11();
    virtual void persistenceSlot12();
    virtual void persistenceSlot13();
    virtual void persistenceSlot14();
    virtual void persistenceSlot15();
    virtual void persistenceSlot16();
    virtual void persistenceSlot17();
    virtual void persistenceSlot18();
    virtual void persistenceSlot19();
    virtual void persistenceSlot20();
    virtual void persistenceSlot21();
    virtual void persistenceSlot22();
    virtual void persistenceSlot23();
    virtual void persistenceSlot24();
    virtual void persistenceSlot25();
    virtual void persistenceSlot26();
    virtual void persistenceSlot27();
    virtual void persistenceSlot28();
    virtual void persistenceSlot29();
    virtual void persistenceSlot30();
    virtual void persistenceSlot31();
    virtual void persistenceSlot32();
    virtual void persistenceSlot33();
    virtual void persistenceSlot34();
    virtual void persistenceSlot35();

private:
    char m_4[12];
};

class CPersistenceObserver {
public:
    virtual void persistenceObserverSlot0();
    virtual void persistenceObserverSlot1();
    virtual void persistenceObserverSlot2();
    virtual void persistenceObserverSlot3();
};

class CSPHPersistenceClientBase : public CPersistenceClientBase, public CPersistenceObserver {
public:
    virtual ~CSPHPersistenceClientBase();

private:
    char m_20[8];
};

class CDriveControlListener {
public:
    virtual ~CDriveControlListener();
    virtual void driveControlSlot0();

private:
    char m_4[12];
};

#endif
