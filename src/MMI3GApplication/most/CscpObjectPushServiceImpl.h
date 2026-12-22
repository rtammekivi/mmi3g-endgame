#ifndef CSCPOBJECTPUSHSERVICEIMPL_H
#define CSCPOBJECTPUSHSERVICEIMPL_H

#pragma interface

#include "CMostServiceImpl.h"

extern const CHBTraceInfo objectPushServiceTrace __asm__("d_09d08da8");

class CscpObjectPushListReader : public Ctemicscpapi {
public:
    CscpObjectPushListReader(const char *name, const char *connection);
    virtual ~CscpObjectPushListReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    virtual void ** getFblockList(unsigned &count);
    virtual int r12();
    virtual int updateFblocks(char **message);
    virtual void requestFblockList();

private:
    char m_140[48];
};

class CscpObjectPushServiceReader : public Ctemicscpapi {
public:
    CscpObjectPushServiceReader(const char *name, int id, const char *connection);
    virtual ~CscpObjectPushServiceReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    const char *fblockName() __asm__("FUN_0922eb78");

private:
    char m_140[20];
};

class CscpobjectpushserviceStub {
public:
    CscpobjectpushserviceStub();
    virtual ~CscpobjectpushserviceStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();

private:
    char m_4[104];
};

class CscpObjectPushServiceImpl;

class CObjectPushWriter {
public:
    CObjectPushWriter(const char *name, unsigned instance, CscpObjectPushServiceImpl *service);
    virtual ~CObjectPushWriter();
    int fblockId() __asm__("FUN_089d9f2a");
    int instanceId() __asm__("FUN_089d9f40");

private:
    char m_4[44];
};

struct CObjectPushFblockEntry {
    CMostSession *session;
    CObjectPushWriter *writer;
    CscpObjectPushServiceReader *reader;
};

class CscpObjectPushServiceImpl : public CscpobjectpushserviceStub, public CHBMOSTDeviceStub, public CHBObject, public CHBTimerListener {
public:
    CscpObjectPushServiceImpl();
    virtual ~CscpObjectPushServiceImpl();
    virtual void processEvent();

private:
    CObjectPushFblockEntry *createFBlocks(void ** list, unsigned count) __asm__("FUN_089d8414");
    void updateFblock() __asm__("FUN_089d86e0");

    CscpObjectPushListReader *m_reader;
    CObjectPushFblockEntry *m_table;
    unsigned m_count;
    CHBTimer *m_timer;
    CtemicscpMutex m_mutex;
};

#endif
