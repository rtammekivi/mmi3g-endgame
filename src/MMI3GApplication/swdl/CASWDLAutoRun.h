#ifndef CASWDLAUTORUN_H
#define CASWDLAUTORUN_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

class CASWDLMediumProperty {
public:
    void update(int medium)
    {
        set(medium);
        notify();
    }
    void set(const int &medium) __asm__("FUN_0860a0dc");
    int notify() __asm__("FUN_0860a110");
};

class CASWDLAutoRun {
public:
    void processSetMediumResult(const int &medium, const CHBString &path) __asm__("FUN_08655788");
    void processIncompatibleModules(const CHBList<CHBString> &modules, const CHBList<CHBString> &others) __asm__("FUN_0865591c");
    void setMediumAccepted(int isAccepted) __asm__("FUN_0865521c");
    void startCompatible() __asm__("FUN_0865528c");
    void abort(const CHBString &message) __asm__("FUN_08655534");

private:
    char m_base[28];
    CASWDLMediumProperty m_medium;
};

#endif
