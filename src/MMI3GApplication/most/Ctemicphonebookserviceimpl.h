#ifndef CTEMICPHONEBOOKSERVICEIMPL_H
#define CTEMICPHONEBOOKSERVICEIMPL_H

#pragma interface

#include "CMostServiceImpl.h"

extern const CHBTraceInfo phonebookServiceTrace __asm__("d_09d08de8");

struct CPhonebookListElement {
    int id;
    int m_4;
    int type;
    int m_c;
};

class CtemicphonebookListReader : public Ctemicscpapi {
public:
    CtemicphonebookListReader(const char *name, const char *connection);
    virtual ~CtemicphonebookListReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    virtual CPhonebookListElement * getFblockList(unsigned &count);
    virtual int r12();
    virtual int updateFblocks(char **message);
    virtual void requestFblockList();

private:
    char m_140[48];
};

class CtemicphonebookServiceReader : public Ctemicscpapi {
public:
    CtemicphonebookServiceReader(const char *name, int id, const char *connection);
    virtual ~CtemicphonebookServiceReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    virtual const char *fblockName();

private:
    char m_140[20];
};

class CtemicphonebookserviceStub {
public:
    CtemicphonebookserviceStub();
    virtual ~CtemicphonebookserviceStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();

private:
    char m_4[104];
};

class Ctemicphonebookserviceimpl;

class CPhonebookWriter {
public:
    CPhonebookWriter(const char *name, unsigned instance, Ctemicphonebookserviceimpl *service);
    virtual ~CPhonebookWriter();
    int fblockId() __asm__("FUN_089db556");
    int instanceId() __asm__("FUN_089db56c");

private:
    char m_4[160];
};

struct CPhonebookFblockEntry {
    CMostSession *session;
    CPhonebookWriter *writer;
    CtemicphonebookServiceReader *reader;
    int type;
};

class Ctemicphonebookserviceimpl : public CtemicphonebookserviceStub, public CHBMOSTDeviceStub, public CHBObject, public CHBTimerListener {
public:
    Ctemicphonebookserviceimpl();
    virtual ~Ctemicphonebookserviceimpl();
    virtual void processEvent();

private:
    CPhonebookFblockEntry *createFBlocks(CPhonebookListElement * list, unsigned count) __asm__("FUN_089da9a4");
    void updateFblock() __asm__("FUN_089dac40");

    int m_fc;
    CtemicphonebookListReader *m_reader;
    CPhonebookFblockEntry *m_table;
    unsigned m_count;
    CHBTimer *m_timer;
    CtemicscpMutex m_mutex;
};

#endif
