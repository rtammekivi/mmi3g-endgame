#ifndef CSPHNAVSISCTRL_H
#define CSPHNAVSISCTRL_H

#pragma interface
#include "../profilemanager/CHBTimer.h"
#include "CSPHNavPresCtrl.h"

class CSisStatus {
public:
    virtual ~CSisStatus();
    virtual int id();
    virtual int slot3();
    virtual int hasError();
    virtual int slot5(); virtual int slot6(); virtual int slot7(); virtual int slot8(); virtual int slot9();
    virtual unsigned char byteValue();
    virtual int slot11(); virtual int slot12(); virtual int slot13(); virtual int slot14(); virtual int slot15();
    virtual int intValue();
    virtual int slot17(); virtual int slot18(); virtual int slot19(); virtual int slot20(); virtual int slot21(); virtual int slot22();
    virtual int slot23(); virtual int slot24(); virtual int slot25(); virtual int slot26(); virtual int slot27(); virtual int slot28();
    virtual int slot29(); virtual int slot30(); virtual int slot31(); virtual int slot32(); virtual int slot33(); virtual int slot34();
    virtual int isValid();
};

class CSPHNavSisCtrl {
public:
    virtual ~CSPHNavSisCtrl();
    void onTimer(CHBTimerEvent *event) __asm__("FUN_08596e9c");
    void requestStatus(CSisStatus *status) __asm__("FUN_08596f7c");

private:
    int m_4[3];
    CSPHNavPresCtrl *m_ctrl;
    int m_20;
    unsigned char m_visible;
    unsigned char m_used;
    int m_height;
    int m_32;
    CHBTimer m_timer;
    int m_satellitesPending;
    int m_56;
    int m_heightPending;
};

#endif
