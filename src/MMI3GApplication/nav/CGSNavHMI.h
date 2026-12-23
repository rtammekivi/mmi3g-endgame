#ifndef CGSNAVHMI_H
#define CGSNAVHMI_H

#pragma interface
#include "CGSNavCtrl.h"
#include "CNavResultCommand.h"

class CSGSActiveHMIStub {
public:
    CSGSActiveHMIStub();
    virtual ~CSGSActiveHMIStub();

private:
    char m_4[104];
};

class CGSNavHMI;
typedef void (CGSNavHMI::*GSNavHmiCallback)();
typedef void (CGSNavHMI::*GSNavHmiSkipCallback)(int steps);

class CGSNavHmiCommand : public CNavCommand {
public:
    explicit CGSNavHmiCommand(int id);
    virtual ~CGSNavHmiCommand();
    void connect(CGSNavHMI *target, GSNavHmiCallback callback, int isPending, int reserved) __asm__("FUN_08db716c");

private:
    int m_16[5];
};

class CGSNavHmiTrigger {
public:
    CGSNavHmiTrigger();

private:
    CNavCommand *m_command;
};

class CGSNavHmiAttribute {
public:
    CGSNavHmiAttribute();

private:
    CNavCommand *m_command;
    int *m_value;
};

struct SGSNavHmiEntries {
    int m_first;
    int m_reserved[3];
};

class CGSNavHmiListReference {
public:
    CGSNavHmiListReference();
    SGSNavHmiEntries *get() __asm__("FUN_08db76c4");

private:
    SGSNavHmiEntries *m_entries;
};

class CGSNavHmiSelectionReference {
public:
    CGSNavHmiSelectionReference();
    SGSNavHmiEntries *get() __asm__("FUN_08db770c");

private:
    SGSNavHmiEntries *m_entries;
};

class CGSNavHmiModeReference {
public:
    CGSNavHmiModeReference();
    SGSNavHmiEntries *get() __asm__("FUN_08db7754");

private:
    SGSNavHmiEntries *m_entries;
};

class CGSNavHmiState {
public:
    CGSNavHmiState();

private:
    int m_0[4];
};

union UGSNavHmiSkipHandler {
    GSNavHmiSkipCallback m_callback;
    CNavCallback m_raw;
};

union UGSNavHmiContinueHandler {
    GSNavHmiCallback m_callback;
    CNavCallback m_raw;
};

class CGSNavHMI : public CSGSActiveHMIStub {
public:
    explicit CGSNavHMI(int id);
    virtual ~CGSNavHMI();
    void requestSkip(const int &mode, int steps) __asm__("FUN_08db7204");
    void requestContinue(const int &mode) __asm__("FUN_08db7298");
    void onReferencesAvailable() __asm__("FUN_08db779c");

private:
    CGSNavHmiCommand m_referencesCommand;
    CGSNavHmiTrigger m_trigger;
    CGSNavHmiAttribute m_firstAttribute;
    CGSNavHmiAttribute m_secondAttribute;
    CGSNavHmiListReference m_listReference;
    CGSNavHmiSelectionReference m_selectionReference;
    CGSNavHmiModeReference m_modeReference;
    int m_list;
    int m_selection;
    int m_mode;
    int m_index;
    UGSNavHmiSkipHandler m_skipHandlers[5];
    UGSNavHmiContinueHandler m_continueHandlers[5];
    CGSNavHmiState m_state;
};

#endif
