#ifndef CRBDIAGIOSUB_H
#define CRBDIAGIOSUB_H

#pragma interface

#include "CDiagWrapper.h"
#include "CRBDiagTimer.h"

class CRBDiagBlockFactory;

struct CDiagNotifyEntry {
    CDiagNotifyEntry(const int &id, const unsigned char &count);

    int m_id;
    unsigned char m_count;
};

class CDiagNotifyMap {
public:
    enum { NotFound = 0xffff };

    CDiagNotifyMap();
    ~CDiagNotifyMap();
    CDiagNotifyEntry &at(int index) __asm__("FUN_093b419c");
    int find(const int &id) const __asm__("FUN_093b46a0");
    int remove(const int &id) __asm__("FUN_093b477c");
    int insert(const int &id, const unsigned char &count) __asm__("FUN_093b4b3c");

private:
    int m_0[7];
};

class CRBDiagIOSub : public CRBDiagBlock {
public:
    enum {
        FunctionGet,
        FunctionSet,
        FunctionSet2,
        FunctionClear,
        FunctionMode,
        FunctionLock,
        FunctionStatus,
        FunctionDenial,
        FunctionNotify,
        FunctionNotifyGet,
        FunctionSendTrigger,
        FunctionClearNotify,
        FunctionFileOpen,
        FunctionFileClose,
        FunctionFileSize,
        FunctionFileRead,
        FunctionFileWrite,
        FunctionAppend,
        FunctionGetEntry,
        FunctionActivateDTC,
        FunctionDeactivateDTC,
        FunctionGetIndex,
        FunctionSetIndex,
        FunctionInitArray,
        FunctionLoad,
        FunctionStore,
        FunctionGetNotify,
        FunctionGetId,
        FunctionNotifyMultible,
        FunctionDelete,
        FunctionSeek,
        FunctionGetWithParams,
        FunctionStart,
        FunctionStop,
        NoFunction = 0xffff
    };

    class Impl : public CDiagClient, public CRBDiagAsyncSection, public CASWDLTimerListener {
    public:
        enum { AnyIndex = -99, Open = -1, SameType = -2 };

        Impl(int subsystem, int id, int subIndex, int type, int isLocal, CRBDiagBlockFactory *factory,
             CRBDiagIOSub *block);
        virtual ~Impl();
        virtual CHBString clientName() const;
        virtual int onRequest(int scope, int id, CDiagParameters *parameters, unsigned char operation);
        virtual void timerExpired();

        int isExternal(int scope, int id) const __asm__("FUN_093b1ba8") __attribute__((pure));
        void addFunction(int function) __asm__("FUN_093b1bc4");
        void addOutput(int output) __asm__("FUN_093b393e");
        int waitForStatus(CRBDiagExecInfo *execInfo) __asm__("FUN_093b1be0");
        int scope(CDiagParameters *values) const __asm__("FUN_093b1c48");
        int id(CDiagParameters *values) const __asm__("FUN_093b1c90");
        int subIndex(CDiagParameters *values) const __asm__("FUN_093b1cec");
        int openKeyCount() const __asm__("FUN_093b1d34");
        int copyParameters(CDiagParameters *values, CDiagParameters **parameters) const __asm__("FUN_093b1d6c");
        int type(CDiagParameters *values) const __asm__("FUN_093b1df8");
        void appendValue(unsigned value, short type, CDiagParameters **result) const __asm__("FUN_093b1ecc");

        int get(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result, int hasParameters)
            __asm__("FUN_093b1f10");
        int set(CRBDiagExecInfo *execInfo, CDiagParameters *values, int isFirst) __asm__("FUN_093b2158");
        int clear(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b2400");
        int setMode(CDiagParameters *values) __asm__("FUN_093b2510");
        int sendTrigger(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b25b8");
        int openFile(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b2698");
        int readFile(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
            __asm__("FUN_093b2860");
        int writeFile(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b2ac4");
        int closeFile(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b2ca0");
        int fileSize(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
            __asm__("FUN_093b2e08");
        int append(CDiagParameters *values) __asm__("FUN_093b2fc4");
        int initArray(CDiagParameters *values) __asm__("FUN_093b307c");
        int activateErrorCode(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b31d0");
        int deactivateErrorCode(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b329c");
        int store(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3368");
        int remove(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3438");
        int seek(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b355c");
        int load(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3654");
        int start(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3758");
        int stop(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3840");
        int clearNotify(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b47b8");
        int notify(CRBDiagExecInfo *execInfo, CDiagParameters *values, int isGet, int isMultiple)
            __asm__("FUN_093b4b78");

    private:
        enum { ArrayUnused, ArraySent, ArrayFilled };

        int m_scope;
        int m_id;
        int m_subIndex;
        int m_openType;
        int m_type;
        int m_isLocal;
        int m_hasGetIndex;
        int m_isAnswered;
        int m_hasStatus;
        int m_hasOutput;
        int m_hasDenial;
        CRBDiagIOSub *m_block;
        CDiagParameters *m_indexed;
        CDiagParameters *m_array;
        unsigned char m_arrayState;
        CDiagNotifyMap m_notifications;
        CHBTimer *m_timer;
    };

    CRBDiagIOSub(int subsystem, int function, int kind, int first, int second, CRBDiagBlockFactory *factory, const char *name,
                 const char *processor);
    virtual ~CRBDiagIOSub();
    virtual const char *functionName(int function) const;
    virtual void addOutput(int output);
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    CHBString logName() const __asm__("FUN_093b40a4");

private:
    int get(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result, int hasParameters)
        __asm__("FUN_093b3e6c");
    int set(CRBDiagExecInfo *execInfo, CDiagParameters *values, int isFirst) __asm__("FUN_093b3e84");
    int clear(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3e9c");
    int setMode(CDiagParameters *values) __asm__("FUN_093b3eb4");
    int notify(CRBDiagExecInfo *execInfo, CDiagParameters *values, int isGet, int isMultiple) __asm__("FUN_093b4d14");
    int clearNotify(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b48cc");
    int sendTrigger(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3ecc");
    int openFile(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3ee4");
    int closeFile(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3efc");
    int writeFile(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3f14");
    int readFile(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
        __asm__("FUN_093b3f2c");
    int fileSize(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
        __asm__("FUN_093b3f44");
    int append(CDiagParameters *values) __asm__("FUN_093b3f5c");
    int getEntry(CDiagParameters *values) __asm__("FUN_093b3f74");
    int activateErrorCode(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3f84");
    int deactivateErrorCode(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3f9c");
    int initArray(CDiagParameters *values) __asm__("FUN_093b3fb4");
    int setIndex(CDiagParameters *values) __asm__("FUN_093b3fcc");
    int getIndex(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b3fe4");
    int store(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b3ffc");
    int start(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b405c");
    int stop(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b4074");
    int load(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b4014");
    int remove(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b402c");
    int seek(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093b4044");
    int lock() __asm__("FUN_093b408c");

    Impl *m_impl;
};

#endif
