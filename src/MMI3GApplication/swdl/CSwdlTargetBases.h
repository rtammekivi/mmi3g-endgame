#ifndef CSWDLTARGETBASES_H
#define CSWDLTARGETBASES_H

#include "CASWDLString.h"

#pragma interface

class CSwdlTargetInterface {
public:
    virtual void target0();
    virtual void target1();
    virtual void target2();
    virtual void target3();
    virtual void target4();
    virtual void target5();
    virtual void target6();
    virtual void target7();
    virtual void target8();
    virtual void target9();
    virtual void target10();
    virtual void target11();
    virtual void target12();
    virtual void target13();
    virtual void target14();
    virtual void target15();
    virtual void target16();
    virtual void target17();
    virtual void target18();
    virtual void target19();
    virtual void target20();
    virtual void target21();
    virtual void target22();
    virtual void target23();
    virtual void target24();
    virtual void target25();
    virtual void target26();
    virtual void target27();
    virtual void target28();
};

class CSwdlIRequests {
public:
    virtual void requests0();
    virtual void requests1();
    virtual void requests2();
    virtual void requests3();
    virtual void requests4();
    virtual void requests5();
    virtual void requests6();
    virtual void requests7();
    virtual void requests8();
    virtual void requests9();
    virtual void requests10();
    virtual void requests11();
    virtual void requests12();
    virtual void requests13();
    virtual void requests14();
    int m_4[3];
};

class CSwdlIStates {
public:
    virtual void states0();
    virtual void states1();
    virtual void states2();
    virtual void states3();
    int m_4[2];
};

class CSwdlIMessages {
public:
    virtual void messages0();
    virtual void messages1();
    virtual void messages2();
    virtual void messages3();
    virtual void messages4();
    virtual void messages5();
    virtual void messages6();
    virtual void messages7();
    virtual void messages8();
    virtual void messages9();
    virtual void messages10();
    virtual void messages11();
    virtual void messages12();
    virtual void messages13();
    virtual void messages14();
    virtual void messages15();
    virtual void messages16();
    virtual void messages17();
    virtual void messages18();
    virtual void messages19();
    virtual void messages20();
    virtual void messages21();
    virtual void messages22();
    virtual void messages23();
    virtual void messages24();
    virtual void messages25();
    virtual void messages26();
    virtual void messages27();
    virtual void messages28();
    virtual void messages29();
    virtual void messages30();
    virtual void messages31();
    virtual void messages32();
    virtual void messages33();
    virtual void messages34();
    virtual void messages35();
    virtual void messages36();
    virtual void messages37();
    virtual void messages38();
    virtual void messages39();
    virtual void messages40();
    virtual void messages41();
    virtual void messages42();
    virtual void messages43();
    virtual void messages44();
    virtual void messages45();
    virtual void messages46();
    virtual void messages47();
    virtual void messages48();
    int m_4[3];
};

class CSwdlITimers {
public:
    virtual void timers0();
    virtual void timers1();
    virtual void timers2();
    virtual void timers3();
    int m_4[2];
};

class CSwdlIResults {
public:
    virtual void results0();
    virtual void results1();
    virtual void results2();
    virtual void results3();
    virtual void results4();
    virtual void results5();
    virtual void results6();
    int m_4[3];
};

class CSwdlIErrors {
public:
    virtual void errors0();
    virtual void errors1();
    virtual void errors2();
    virtual void errors3();
    int m_4[2];
};

class CSwdlEvents {
public:
    virtual void event0();
    virtual void event1();
    virtual void event2();
    int m_4;
};

class CSwdlTargetBase : public CSwdlTargetInterface,
                        public CSwdlIRequests,
                        public CSwdlIStates,
                        public CSwdlIMessages,
                        public CSwdlITimers,
                        public CSwdlIResults,
                        public CSwdlIErrors,
                        public CSwdlEvents {
public:
    CSwdlTargetBase(const CHBString &name, int, int, int, int);
    ~CSwdlTargetBase();
    void startUpdate() __asm__("FUN_086b172c");
    void startJob(int part, int size) __asm__("FUN_086b172c");
    void updateFailed(int reason) __asm__("FUN_086b1870");
    void setProgress(int progress) __asm__("FUN_086b19c4");
    void updateFinished() __asm__("FUN_086b1a1c");
    void showMessage(int kind, const CHBString &text) __asm__("FUN_086b1a6c");
    void reportPercent(char percent) __asm__("FUN_086b1aec");
    void stopTimer() __asm__("FUN_086b1b40");
    void rejectUpdate(int job) __asm__("FUN_086b1d80");
    void sendState(int part, int state) __asm__("FUN_086b2a78");
    void setReady(int ready) __asm__("FUN_086b2bd4");

    int m_60[25];
    unsigned m_fileSize;
    int m_c8[4];
    int m_isBusy;
    int m_dc[15];
};

class CSwdlWorker {
public:
    virtual void run();
    virtual void release();
};

class CSwdlDeviceVersion {
public:
    CSwdlDeviceVersion();
    ~CSwdlDeviceVersion();
    int putText(const CASWDLString &text) __asm__("FUN_086e44f8");
    int setName(const CASWDLString &name, int create) __asm__("FUN_086e5588");
    int store(const CASWDLString &text) __asm__("FUN_086e4ffc");
    int removeFile(const CASWDLString &name) __asm__("FUN_086e4b88");
    int m_0[40];
};

#endif
